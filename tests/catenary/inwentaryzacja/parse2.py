import re, glob, sys
ROW = re.compile(r'([4-9]\d{3})\s*[-—–~_.]?\s*(\d{1,2})(?!\d)(.*)$')
def qty_tokens(rest):
    rest = rest.replace('szt.', ' ').replace('szt', ' ').replace('sz.', ' ').replace('sz ', ' ')
    rest = re.sub(r'\b[mM]\b', ' ', rest)
    toks = re.findall(r'\d+[,.]\d+|\d+|-|—|–', rest)
    return ['-' if t in '-—–' else t for t in toks]
def cards(tag):
    res = {}
    for f in sorted(glob.glob(f'tests/catenary/inwentaryzacja/ocr/{tag}/t*.txt')):
        t = open(f).read()
        foot, _, table = t.partition('#TABLE')
        m = re.findall(r'\b(\d{2})\s*[-–—~]\s*(\d{4})\b', foot) or re.findall(r'\b(\d{2})\s*[-–—~]\s*(\d{4})\b', t)
        if not m: continue
        card = m[-1][1]
        rows = []
        for line in table.split('\n'):
            mm = ROW.search(line)
            if not mm or mm.group(1) == card: continue
            rows.append((f'{mm.group(1)}-{int(mm.group(2))}', qty_tokens(mm.group(3))))
        page = int(f[-7:-4])
        d = res.setdefault(card, {'pages': [], 'rows': []})
        d['pages'].append(page); d['rows'] += rows
    return res
if __name__ == '__main__':
    r = cards(sys.argv[1])
    for c in sorted(r):
        print(c, r[c]['pages'])
        for p, q in r[c]['rows']: print('   ', p, ' '.join(q))

def executions(tag, page):
    t = open(f'tests/catenary/inwentaryzacja/ocr/{tag}/t{page:03d}.txt').read().split('#TABLE')[-1].split('\n')
    for i, line in enumerate(t):
        if 'katalog' in line:
            cand = [line[line.find('katalog'):]] + t[i + 1:i + 3]
            for c in cand:
                ds = re.findall(r'(?<![\d,.])([1-9])(?![\d,.-])', c.replace('ean.', '').replace('Jedn', ''))
                if len(ds) >= 1 and all(int(a) < int(b) for a, b in zip(ds, ds[1:])) and not ROW.search(c): return [int(x) for x in ds]
    return None
