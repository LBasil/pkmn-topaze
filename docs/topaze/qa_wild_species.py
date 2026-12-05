#!/usr/bin/env python3
"""Passe qualite (05/12) : familles de 1re generation absentes des sauvages du jeu principal (avant la Ligue).

Avant : Abo, Otaria, Kokiyas, Elektek et Magmar n'etaient rencontrables qu'au post-game. On les place la ou le decor
et leurs types (ceux du hack) les justifient :
- Abo (Poison ; Arbok Poison/Acier, le serpent fetiche d'Onybris) : Route 11 et Route 8, herbes seches ;
- Otaria et Kokiyas (Eau, Glace a l'evolution) : le bassin enneige de Bourg Quartz (surf et Bonne/Super Canne) ;
- Elektek (Electrik) : la Centrale de la Route 10 ;
- Magmar (Feu) : le volcan Ecume.
Diversite : la centrale de Chrondrolia (ex-Manoir) recoit une faune electrique (Magneton, Electrode, Elektek,
Raichu) a cote des rats et des fumees ; Excelangue sur la Route 11 (absent de la version Rouge Feu) ;
Sablaireau sur la Route 23 ; Magmar aussi au fond du volcan.
Usage : python3 docs/topaze/qa_wild_species.py .   (idempotent : chaque emplacement recoit une valeur absolue)
"""
import json, sys, os

R = sys.argv[1] if len(sys.argv) > 1 else '.'
P = os.path.join(R, 'src/data/wild_encounters.json')
# (carte, table, emplacement) -> (espece, niv min, niv max)
SLOTS = {
    ('MAP_ROUTE11', 'land_mons', 3): ('SPECIES_EKANS', 22, 22),         # 10 %
    ('MAP_ROUTE11', 'land_mons', 7): ('SPECIES_EKANS', 24, 24),         # 5 %
    ('MAP_ROUTE8', 'land_mons', 9): ('SPECIES_EKANS', 25, 25),          # 4 %
    ('MAP_ROUTE8', 'land_mons', 11): ('SPECIES_ARBOK', 28, 28),         # 1 %
    ('MAP_CELADON_CITY', 'water_mons', 0): ('SPECIES_SEEL', 36, 40),    # 60 %
    ('MAP_CELADON_CITY', 'water_mons', 3): ('SPECIES_DEWGONG', 39, 43), # 4 %
    ('MAP_CELADON_CITY', 'fishing_mons', 2): ('SPECIES_SHELLDER', 20, 25),
    ('MAP_CELADON_CITY', 'fishing_mons', 3): ('SPECIES_SHELLDER', 22, 27),
    ('MAP_CELADON_CITY', 'fishing_mons', 5): ('SPECIES_SHELLDER', 30, 35),
    ('MAP_CELADON_CITY', 'fishing_mons', 6): ('SPECIES_SEEL', 30, 35),
    ('MAP_POWER_PLANT', 'land_mons', 4): ('SPECIES_ELECTABUZZ', 38, 38),  # 10 %
    ('MAP_POWER_PLANT', 'land_mons', 11): ('SPECIES_ELECTABUZZ', 44, 44), # 1 %
    ('MAP_SEAFOAM_ISLANDS_1F', 'land_mons', 9): ('SPECIES_MAGMAR', 51, 51),   # 4 %
    ('MAP_SEAFOAM_ISLANDS_B1F', 'land_mons', 9): ('SPECIES_MAGMAR', 51, 51),
    ('MAP_SEAFOAM_ISLANDS_B2F', 'land_mons', 9): ('SPECIES_MAGMAR', 52, 52),
    ('MAP_ROUTE11', 'land_mons', 10): ('SPECIES_LICKITUNG', 25, 25),     # 1 %
    ('MAP_ROUTE23', 'land_mons', 8): ('SPECIES_SANDSLASH', 52, 52),
    ('MAP_ROUTE23', 'land_mons', 10): ('SPECIES_SANDSLASH', 54, 54),
    ('MAP_SEAFOAM_ISLANDS_B3F', 'land_mons', 9): ('SPECIES_MAGMAR', 52, 52),
    ('MAP_SEAFOAM_ISLANDS_B4F', 'land_mons', 9): ('SPECIES_MAGMAR', 53, 53),
    ('MAP_POKEMON_MANSION_1F', 'land_mons', 0): ('SPECIES_MAGNETON', 47, 47),
    ('MAP_POKEMON_MANSION_1F', 'land_mons', 2): ('SPECIES_ELECTRODE', 48, 48),
    ('MAP_POKEMON_MANSION_1F', 'land_mons', 4): ('SPECIES_ELECTABUZZ', 48, 48),
    ('MAP_POKEMON_MANSION_1F', 'land_mons', 8): ('SPECIES_MAGNETON', 50, 50),
    ('MAP_POKEMON_MANSION_1F', 'land_mons', 10): ('SPECIES_RAICHU', 50, 50),
    ('MAP_POKEMON_MANSION_2F', 'land_mons', 0): ('SPECIES_MAGNETON', 47, 47),
    ('MAP_POKEMON_MANSION_2F', 'land_mons', 2): ('SPECIES_ELECTRODE', 48, 48),
    ('MAP_POKEMON_MANSION_2F', 'land_mons', 4): ('SPECIES_ELECTABUZZ', 48, 48),
    ('MAP_POKEMON_MANSION_2F', 'land_mons', 8): ('SPECIES_MAGNETON', 50, 50),
    ('MAP_POKEMON_MANSION_2F', 'land_mons', 10): ('SPECIES_RAICHU', 50, 50),
    ('MAP_POKEMON_MANSION_3F', 'land_mons', 0): ('SPECIES_MAGNETON', 47, 47),
    ('MAP_POKEMON_MANSION_3F', 'land_mons', 2): ('SPECIES_ELECTRODE', 48, 48),
    ('MAP_POKEMON_MANSION_3F', 'land_mons', 4): ('SPECIES_ELECTABUZZ', 48, 48),
    ('MAP_POKEMON_MANSION_3F', 'land_mons', 8): ('SPECIES_MAGNETON', 50, 50),
    ('MAP_POKEMON_MANSION_3F', 'land_mons', 10): ('SPECIES_RAICHU', 50, 50),
    ('MAP_POKEMON_MANSION_B1F', 'land_mons', 0): ('SPECIES_MAGNETON', 47, 47),
    ('MAP_POKEMON_MANSION_B1F', 'land_mons', 2): ('SPECIES_ELECTRODE', 48, 48),
    ('MAP_POKEMON_MANSION_B1F', 'land_mons', 4): ('SPECIES_ELECTABUZZ', 48, 48),
    ('MAP_POKEMON_MANSION_B1F', 'land_mons', 8): ('SPECIES_MAGNETON', 50, 50),
    ('MAP_POKEMON_MANSION_B1F', 'land_mons', 10): ('SPECIES_RAICHU', 50, 50),
}


def main():
    j = json.load(open(P)); n = 0
    for e in j['wild_encounter_groups'][0]['encounters']:
        for (mp, k, i), (sp, lo, hi) in SLOTS.items():
            if e['map'] == mp:
                m = e[k]['mons'][i]
                if (m['species'], m['min_level'], m['max_level']) != (sp, lo, hi):
                    m['species'], m['min_level'], m['max_level'] = sp, lo, hi; n += 1
    open(P, 'w').write(json.dumps(j, indent=2) + '\n')
    print('emplacements modifies :', n)


if __name__ == '__main__':
    main()
