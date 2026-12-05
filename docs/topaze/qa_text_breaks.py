#!/usr/bin/env python3
"""Passe qualite des dialogues (05/12) : dans une boite de dialogue (2 lignes), seul le 1er saut d'un paragraphe est \\n ;
les suivants doivent etre \\l (defilement). Un \\n de plus ecrit sur une 3e ligne hors de la boite : le texte disparait.
Corrige les textes des cartes (data/maps/*/text.inc et scripts.inc) et les traductions (i18n/fr/*.json).
Usage : python3 docs/topaze/qa_text_breaks.py .   (idempotent)"""
import re, sys, os, glob, json
R = sys.argv[1] if len(sys.argv) > 1 else '.'

def fix(t):
    out = []
    for para in t.split('\\p'):
        n = [0]
        def rep(m):
            n[0] += 1
            return m.group(0) if n[0] == 1 else '\\l'
        out.append(re.sub(r'\\[nl]', rep, para))
    return '\\p'.join(out)

def main():
    nm = nf = 0
    for f in glob.glob(os.path.join(R, 'data/maps/*/text.inc')) + glob.glob(os.path.join(R, 'data/maps/*/scripts.inc')):
        s = open(f, encoding='utf-8').read()
        def blk(m):
            nonlocal nm
            body = m.group(2)
            joined = ''.join(re.findall(r'\.string "(.*)"', body))
            fixed = fix(joined)
            if fixed == joined: return m.group(0)
            nm += 1
            # on garde le decoupage en .string : un \n devient \l au meme endroit
            lines = body.split('\n'); res = []; cnt = 0
            for para_i, l in enumerate(lines):
                res.append(l)
            new = body
            # reconstruit en remplacant sequentiellement les sauts
            it = iter(re.findall(r'\\[nlp]', fixed))
            new = re.sub(r'\\[nlp]', lambda _m: next(it), body)
            return m.group(1) + new
        s2 = re.sub(r'^(\w+::\n)((?:[ \t]*\.string .*\n?)+)', blk, s, flags=re.M)
        if s2 != s: open(f, 'w', encoding='utf-8').write(s2)
    for p in glob.glob(os.path.join(R, 'i18n/fr/*.json')):
        d = json.load(open(p, encoding='utf-8')); ch = False
        for k, v in d.items():
            for key in ('fr', 'en'):
                if key in v and fix(v[key]) != v[key]:
                    v[key] = fix(v[key]); ch = True; nf += key == 'fr'
        if ch:
            json.dump(d, open(p, 'w', encoding='utf-8'), ensure_ascii=False, indent=1, sort_keys=True); open(p, 'a').write('\n')
    print('textes EN corriges : %d ; traductions FR corrigees : %d' % (nm, nf))

if __name__ == '__main__':
    main()
