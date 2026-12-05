#!/usr/bin/env python3
"""Passe qualite des Pokemon sauvages (05/12) : coherence des niveaux avec la progression et avec les evolutions.

1. Bandes de niveau du parcours principal : chaque table (herbe, surf, Eclate-Roc, Super/Bonne Canne) est remise a
   l'echelle de l'etape ou le joueur y arrive (ordre du jeu : Hera 29 -> Tour Spinelle -> Grim 38 -> Achlys 44 -> Surf
   -> Nox 53 -> Route 21 / Chrondrolia -> Eddie 56 -> raid -> volcan Ecume -> Hepha 60 -> Route 23 / Route Victoire).
   La forme de la table est conservee (interpolation lineaire de l'ancienne plage vers la nouvelle) ; la Canne simple
   (emplacements 0-1) n'est pas touchee.
2. Evolutions : une forme de base rencontree 8 niveaux ou plus au-dessus de son niveau d'evolution devient la forme
   evoluee (si l'espece de base reste rencontrable ailleurs) ; une forme evoluee rencontree sous son niveau minimal
   plausible est remontee a ce niveau.
Usage : python3 docs/topaze/qa_wild_levels.py .   (idempotent : les bandes sont des cibles absolues)
"""
import json, re, sys, os

R = sys.argv[1] if len(sys.argv) > 1 else '.'
P = os.path.join(R, 'src/data/wild_encounters.json')

# carte -> {type de table: (min, max)}  ; 'fish' = Bonne + Super Canne
BANDS = {
    'MAP_ROCK_TUNNEL_1F': {'land_mons': (27, 32)},
    'MAP_ROCK_TUNNEL_B1F': {'land_mons': (27, 32), 'rock_smash_mons': (26, 36)},
    'MAP_POKEMON_TOWER_3F': {'land_mons': (26, 31)},
    'MAP_POKEMON_TOWER_4F': {'land_mons': (26, 31)},
    'MAP_POKEMON_TOWER_5F': {'land_mons': (26, 31)},
    'MAP_POKEMON_TOWER_6F': {'land_mons': (27, 32)},
    'MAP_POKEMON_TOWER_7F': {'land_mons': (28, 33)},
    'MAP_POWER_PLANT': {'land_mons': (38, 44)},
    'MAP_ROUTE13': {'water_mons': (33, 41)},
    'MAP_PALLET_TOWN': {'water_mons': (40, 46), 'fish': (36, 46)},
    'MAP_ROUTE21_NORTH': {'land_mons': (44, 50), 'water_mons': (42, 50), 'fish': (40, 50)},
    'MAP_ROUTE21_SOUTH': {'land_mons': (44, 50), 'water_mons': (42, 50), 'fish': (40, 50)},
    'MAP_CINNABAR_ISLAND': {'water_mons': (46, 52), 'fish': (42, 52)},
    'MAP_POKEMON_MANSION_1F': {'land_mons': (46, 52)},
    'MAP_POKEMON_MANSION_2F': {'land_mons': (46, 52)},
    'MAP_POKEMON_MANSION_3F': {'land_mons': (46, 52)},
    'MAP_POKEMON_MANSION_B1F': {'land_mons': (47, 53)},
    'MAP_ROUTE19': {'water_mons': (48, 54), 'fish': (44, 54)},
    'MAP_ROUTE20': {'water_mons': (48, 54), 'fish': (44, 54)},
    'MAP_SEAFOAM_ISLANDS_1F': {'land_mons': (49, 55)},
    'MAP_SEAFOAM_ISLANDS_B1F': {'land_mons': (49, 55)},
    'MAP_SEAFOAM_ISLANDS_B2F': {'land_mons': (50, 55)},
    'MAP_SEAFOAM_ISLANDS_B3F': {'land_mons': (50, 56), 'water_mons': (48, 56), 'fish': (46, 54)},
    'MAP_SEAFOAM_ISLANDS_B4F': {'land_mons': (50, 56), 'water_mons': (48, 56), 'fish': (46, 54)},
    'MAP_ROUTE23': {'land_mons': (52, 58)},
    'MAP_VICTORY_ROAD_1F': {'land_mons': (53, 59)},
    'MAP_VICTORY_ROAD_2F': {'land_mons': (54, 60)},
    'MAP_VICTORY_ROAD_3F': {'land_mons': (53, 59)},
}
FISH_ROD_SLOTS = range(2, 10)   # Bonne Canne 2-4, Super Canne 5-9
NO_EVOLVE_MAPS = {'MAP_PROFESSOR_RESERVE'}      # reserve des starters : formes de base voulues
NO_EVOLVE_FROM = {'SPECIES_MAGIKARP'}      # Magicarpe peche a haut niveau : clin d'oeil d'origine, on le garde
# formes finales qu'on ne veut pas voir surgir dans l'herbe (starters, pseudo-legendaires)
NO_EVOLVE_INTO = {'SPECIES_' + x for x in 'VENUSAUR CHARIZARD BLASTOISE MEGANIUM TYPHLOSION FERALIGATR SCEPTILE BLAZIKEN SWAMPERT METANG METAGROSS DRAGONITE TYRANITAR SALAMENCE'.split()}


def evolutions(root):
    s = open(os.path.join(root, 'src/data/pokemon/evolution.h')).read(); out = {}
    for m in re.finditer(r'\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\},\s*\n', s):
        out[m.group(1)] = re.findall(r'\{(EVO_\w+),\s*(\w+),\s*(SPECIES_\w+)\}', m.group(2) + '}')
    return out


def min_level(sp, pv):
    if sp not in pv: return 1
    best = 999
    for a, meth, par in pv[sp]:
        base = min_level(a, pv)
        best = min(best, max(base, int(par)) if meth.startswith('EVO_LEVEL') else base)
    return best


def remap(mons, idx, lo, hi):
    olo = min(mons[i]['min_level'] for i in idx); ohi = max(mons[i]['max_level'] for i in idx)
    f = (lambda x: lo) if ohi == olo else (lambda x: round(lo + (x - olo) * (hi - lo) / (ohi - olo)))
    for i in idx:
        mons[i]['min_level'] = f(mons[i]['min_level']); mons[i]['max_level'] = max(mons[i]['min_level'], f(mons[i]['max_level']))


def main():
    j = json.load(open(P)); enc = j['wild_encounter_groups'][0]['encounters']
    for e in enc:
        for k, (lo, hi) in BANDS.get(e['map'], {}).items():
            if k == 'fish':
                if 'fishing_mons' in e: remap(e['fishing_mons']['mons'], [i for i in FISH_ROD_SLOTS if i < len(e['fishing_mons']['mons'])], lo, hi)
            elif k in e:
                m = e[k]['mons']; remap(m, range(len(m)), lo, hi)
    ev = evolutions(R); pv = {}
    for a, l in ev.items():
        for meth, par, b in l: pv.setdefault(b, []).append((a, meth, par))
    evolved = raised = 0; done = []
    before = {m['species'] for e in enc for v in e.values() if isinstance(v, dict) and 'mons' in v for m in v['mons']}
    for e in enc:
        for k, v in e.items():
            if not (isinstance(v, dict) and 'mons' in v): continue
            for i, m in enumerate(v['mons']):
                if k == 'fishing_mons' and i < 2: continue
                for _ in range(3):      # une evolution peut en appeler une autre (Chenipan 25 -> Papilusion)
                    lv = [(meth, int(par), to) for meth, par, to in ev.get(m['species'], []) if meth == 'EVO_LEVEL']
                    if len(lv) == 1 and lv[0][1] > 10 and lv[0][2] not in NO_EVOLVE_INTO and m['species'] not in NO_EVOLVE_FROM and e['map'] not in NO_EVOLVE_MAPS and m['min_level'] >= lv[0][1] + 8:
                        done.append((m, m['species'])); m['species'] = lv[0][2]; evolved += 1
                    else: break
                ml = min_level(m['species'], pv)
                if m['min_level'] < ml - 2:
                    d = ml - m['min_level']; m['min_level'] += d; m['max_level'] = max(m['max_level'], m['min_level']); raised += 1
    after = {m['species'] for e in enc for v in e.values() if isinstance(v, dict) and 'mons' in v for m in v['mons']}
    for lost in before - after:      # l'espece de base ne doit jamais disparaitre : on annule ses evolutions (la premiere suffit)
        for m, old in sorted([d for d in done if d[1] == lost], key=lambda d: d[0]['min_level'])[:1]: m['species'] = old; evolved -= 1
    open(P, 'w').write(json.dumps(j, indent=2) + '\n')
    print('bandes appliquees : %d cartes ; formes evoluees : %d ; niveaux remontes : %d' % (len(BANDS), evolved, raised))


if __name__ == '__main__':
    main()
