import re, sys, collections
sys.path.insert(0, 'tests/catenary/inwentaryzacja/ocr')
from parse2 import cards
tags = sys.argv[1].split(','); dump = sys.argv[2]
ocr = {}
for t in tags:
    for c, v in cards(t).items(): ocr.setdefault(c, v)
ours = collections.defaultdict(lambda: collections.defaultdict(set))
for line in open(dump):
    m = re.match(r'(\d{4}) (\d+) \|(.*)\|', line)
    if m:
        for f, v in re.findall(r'(\d{4})-(\w+) x', m.group(3)): ours[m.group(1)][f].add(v)
skipf = set([f'62{i:02d}' for i in range(1, 13)] + ['4240', '4250', '4260', '4290', '4490', '6301', '6311', '5440', '9811'])
def skipfam(f): return f[:2] in ('13', '14', '15', '16', '17', '18', '19', '30', '31') or f[:2] == '46' or f[0] == '8' or f in skipf
diff = collections.defaultdict(set)
for card in sorted(ours):
    if card not in ocr: continue
    want = collections.defaultdict(set)
    for p, q in ocr[card]['rows']:
        f, v = p.split('-'); want[f].add(int(v))
    for f, vs in ours[card].items():
        if skipfam(f) or f not in want: continue
        hv = set()
        for v in vs:
            d = re.sub(r'\D', '', v)
            if d: hv.add(int(d))
        if hv != want[f]:
            diff[(f, tuple(sorted(want[f])), tuple(sorted(hv)))].add(card)
for k, c in sorted(diff.items(), key=lambda x: (-len(x[1]), x[0])):
    print(f'{k[0]}: karta {list(k[1])} nasze {list(k[2])}  ({len(c)}) ', ' '.join(sorted(c))[:160])
