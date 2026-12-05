import re, sys, collections
sys.path.insert(0, 'tests/catenary/inwentaryzacja/ocr')
from parse2 import cards
tags = sys.argv[1].split(','); dump = sys.argv[2]
ocr = {}
for t in tags:
    for c, v in cards(t).items(): v['tag'] = t; ocr.setdefault(c, v)
ours = collections.defaultdict(set)
for line in open(dump):
    m = re.match(r'(\d{4}) (\d+) \|(.*)\|', line)
    if m:
        for p in re.findall(r'(\d{4})-\w+ x', m.group(3)): ours[m.group(1)].add(p)
SCENE = {'6301', '6311', '5440', '6309', '5270', '6305', '5290', '6303'}
ARMS = {f'62{i:02d}' for i in range(1, 13)}
def skipfam(f): return f[:2] in ('13', '14', '15', '16', '17', '18', '19', '30', '31') or f[:2] == '46' or f[0] == '8'
alias = {'4490': '9811'}
miss = collections.defaultdict(set); extra = collections.defaultdict(set); nocard = []
for card in sorted(ours):
    if card not in ocr: nocard.append(card); continue
    have = {alias.get(f, f) for f in ours[card] if not skipfam(f)}
    want = {p.split('-')[0] for p, q in ocr[card]['rows'] if not skipfam(p.split('-')[0])}
    arms = bool(have & ARMS)
    for f in want - have:
        if f in SCENE or (f in ('4110', '4130') and arms): continue
        miss[f].add(card)
    for f in have - want: extra[f].add(card)
print('KART:', len(ours), 'z OCR:', len(ours) - len(nocard))
print('BRAK:'); [print('  ', f, len(c), ' '.join(sorted(c))[:300]) for f, c in sorted(miss.items(), key=lambda x: -len(x[1]))]
print('NADMIAR:'); [print('  ', f, len(c), ' '.join(sorted(c))[:300]) for f, c in sorted(extra.items(), key=lambda x: -len(x[1]))]
print('BEZ OCR:', ' '.join(nocard))
