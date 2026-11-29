#!/usr/bin/env python3
# Wpisy "lpn" do traction_supports.txt z modeli t3d poprzeczników LPN (użytkownik 2026-11-29): python3 gen_lpn.py <katalog z lpn-*.t3d>
# Nazwa: lpn-<układ v/h><ramię p/w>-<funkcja p przelot / o odporowy / k krzyżowo-kotwowy / kk krańcowy>-<wysokość n/w>[o]-<nr>.
# Punkty kabli wire_N (wielkość liter dowolna) po kolei 1, 2, 3, ... (od 2026-11-29 bez względu na wysokość); odporowy i krańcowy:
# 1..n i n+1..2n. Krzyżowo-kotwowy: punkty wire_Na / wire_Nb (strony przęseł a i b) - na razie jako przelot przez izolatory a.
# Pivoty mount_N: położenie i osie (wierszami jak w t3d), osie tylko gdy obrócone.
import os, re, sys

def submodels(path):
    lines = open(path, encoding='latin-1').read().split('\n')
    name, matrix = None, None
    for i, line in enumerate(lines):
        text = line.strip()
        if text.startswith('Name:'):
            name = text[5:].strip()
        elif text.startswith('Transform:'):
            matrix = [[float(v) for v in lines[i + k].split()] for k in range(1, 5)]
        elif text.startswith('NumVerts:') and int(text.split()[1]) == 0 and name is not None and matrix is not None:
            yield name, matrix

def number(value):
    text = f'{value:.4f}'.rstrip('0').rstrip('.')
    return '0' if text in ('-0', '') else text

def entry(path):
    stem = os.path.splitext(os.path.basename(path))[0]
    parts = stem.split('-')
    if len(parts) < 5 or parts[0] != 'lpn':
        return None
    layout, function, height = parts[1], parts[2], parts[3]
    wires, mounts = {}, {}
    for name, matrix in submodels(path):
        low = name.lower()
        found = re.fullmatch(r'wire_(\d+)([ab]?)', low)
        if found:
            if function == 'k' and found.group(2) != 'a':
                continue
            wires[int(found.group(1))] = matrix[3][:3]
            continue
        found = re.fullmatch(r'mount_(\d+)', low)
        if found:
            mounts[int(found.group(1))] = matrix
    words = ['lpn', stem, 'model', 'siec_trakcyjna/lpn/' + stem]
    words.append('strain' if function == 'o' else 'through')
    if function == 'kk':
        words.append('terminal')
    if height.startswith('w'):
        words.append('high')
    if height.endswith('o'):
        words.append('arrester')
    if len(layout) > 1 and layout[1] == 'w':
        words.append('swing')
    for key in sorted(wires):
        words += ['wire'] + [number(v) for v in wires[key]]
    for key in sorted(mounts):
        matrix = mounts[key]
        words += ['mount'] + [number(v) for v in matrix[3][:3]]
        axes = [round(matrix[r][c], 4) for r in range(3) for c in range(3)]
        if axes != [1, 0, 0, 0, 1, 0, 0, 0, 1]:
            words += ['axes'] + [number(v) for v in axes]
    words.append('endlpn')
    return ' '.join(words)

if __name__ == '__main__':
    folder = sys.argv[1]
    for file in sorted(os.listdir(folder)):
        if file.startswith('lpn-') and file.endswith('.t3d'):
            line = entry(os.path.join(folder, file))
            if line:
                print(line)
