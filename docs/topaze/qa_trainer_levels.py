#!/usr/bin/env python3
"""Passe qualite des dresseurs (05/12) : plus aucun combat d'histoire plus faible que le champion battu juste avant.

Chaque equipe listee est decalee en bloc (meme ecart entre ses Pokemon) pour que son plus haut niveau atteigne la cible.
Ordre du jeu : Achlys 44 -> tour Hematek (rival, Kronos) -> Nox 53 -> Chrondrolia -> Eddie 56 -> raid (Selene)
-> volcan Ecume (sbires, Kronos) -> Hepha 60 -> Route 22 (rival) -> Route Victoire / repaire (58-62) -> tournoi -> boss.
Usage : python3 docs/topaze/qa_trainer_levels.py .   (idempotent : cibles absolues)
"""
import re, sys, os

R = sys.argv[1] if len(sys.argv) > 1 else '.'
TARGET_MAX = {
    # tour Hematek (apres le 5e badge, Achlys 44 ; avant Nox 53)
    'TRAINER_BOSS_GIOVANNI_2': 50,                          # KRONOS, 11F
    'TRAINER_RIVAL_SILPH_SQUIRTLE': 49, 'TRAINER_RIVAL_SILPH_BULBASAUR': 49, 'TRAINER_RIVAL_SILPH_CHARMANDER': 49,
    # raid de la centrale de Chrondrolia (apres Eddie 56)
    'TRAINER_AQUA_ADMIN_SHELLY': 58,                        # SELENE, 2e duel
    # volcan Ecume (apres le raid, avant Hepha 60)
    'TRAINER_RS_TUBER_M': 56, 'TRAINER_RS_BEAUTY': 56, 'TRAINER_RS_GENTLEMAN': 56,
    'TRAINER_AQUA_ADMIN_MATT': 59,                          # KRONOS, B4F
    # Route 22 (apres Hepha 60, avant la Route Victoire)
    'TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE': 62, 'TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR': 62, 'TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER': 62,
    # tournoi de la Ligue (apres le repaire 58-62) : montee reguliere jusqu'au boss
    'TRAINER_LEAGUE_SEKO': 57, 'TRAINER_LEAGUE_MAY': 58, 'TRAINER_LEAGUE_BRENDAN': 59, 'TRAINER_LEAGUE_GOLD': 60,
    'TRAINER_LEAGUE_CRYSTAL': 61, 'TRAINER_LEAGUE_LEAF': 62, 'TRAINER_LEAGUE_ZEPHYR': 63, 'TRAINER_LEAGUE_BLUE': 64,
    'TRAINER_LEAGUE_N': 65, 'TRAINER_LEAGUE_CHEN': 66, 'TRAINER_LEAGUE_BOSS': 68,
    # les PROCHES (amis de Basil) ne se combattent qu'apres la Ligue (fin 1, joueur 68+) et doivent pouvoir l'ecraser :
    # avant, THOMAS (24-28) ou LOLA (30-34) etaient des formalites au post-game
    'TRAINER_PROCHE_THOMAS': 72, 'TRAINER_PROCHE_LOLA': 73, 'TRAINER_PROCHE_JORDAN': 74, 'TRAINER_PROCHE_VIOLETTE': 75,
    'TRAINER_PROCHE_EDOUARD': 76, 'TRAINER_PROCHE_EMMA': 77, 'TRAINER_PROCHE_GAUTHIER': 78, 'TRAINER_PROCHE_CHLOE': 79,
    'TRAINER_PROCHE_VINCENT': 80, 'TRAINER_PROCHE_THIBAULT': 81, 'TRAINER_PROCHE_NATHAN': 82,
}


def main():
    th = open(os.path.join(R, 'src/data/trainers.h')).read()
    pp = os.path.join(R, 'src/data/trainer_parties.h'); tp = open(pp).read()
    for tr, top in TARGET_MAX.items():
        m = re.search(r'\[%s\] = \{.*?_MOVES\((\w+)\)' % tr, th, re.S)
        if not m: print('absent :', tr); continue
        b = re.search(r'(%s\[\] = \{)(.*?)(\n\};)' % m.group(1), tp, re.S)
        lv = [int(x) for x in re.findall(r'\.lvl = (\d+)', b.group(2))]
        d = top - max(lv)
        if d == 0: continue
        body = re.sub(r'\.lvl = (\d+)', lambda x: '.lvl = %d' % min(100, int(x.group(1)) + d), b.group(2))
        tp = tp[:b.start(2)] + body + tp[b.end(2):]
        print('%-42s %s -> +%d' % (tr, lv, d))
    open(pp, 'w').write(tp)


if __name__ == '__main__':
    main()
