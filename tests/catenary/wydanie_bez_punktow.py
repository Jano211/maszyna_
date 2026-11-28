# Paczka na wydanie: usuwa z modeli t3d sieci trakcyjnej puste submodele-punkty (wire_N, end, eye, hook, top...).
# Exe ich nie czyta - punkty są przepisane do data/traction_*.txt - a każdy pusty submodel to praca CPU w każdej klatce,
# przy tysiącach klocków na dużej stacji odczuwalna (użytkownik 2026-11-28). Wersja robocza zostaje z punktami (z nich generujemy
# dane dla nowych modeli).
#
# Użycie: python wydanie_bez_punktow.py <katalog_wejsciowy> <katalog_wyjsciowy>
#   przechodzi rekurencyjnie po *.t3d, zapisuje kopie bez pustych punktów w tej samej strukturze katalogów; wejścia nie rusza.
# Usuwany jest submodel bez wierzchołków (NumVerts: 0), bez animacji, który nie jest rodzicem żadnego innego submodelu.
import os
import re
import sys

SEPARATOR = re.compile(r'^\s*//-{10,}')


def blocks(text):
    """Dzieli plik t3d na blok nagłówka i bloki submodeli (każdy od linii z kreskami)."""
    lines = text.splitlines(keepends=True)
    head, parts, current = [], [], None
    for line in lines:
        if SEPARATOR.match(line):
            if current is not None:
                parts.append(current)
            current = [line]
        elif current is None:
            head.append(line)
        else:
            current.append(line)
    if current is not None:
        parts.append(current)
    return head, parts


def field(block, name):
    for line in block:
        stripped = line.strip()
        if stripped.lower().startswith(name.lower() + ':'):
            return stripped.split(':', 1)[1].strip()
    return None


def strip(text):
    head, parts = blocks(text)
    # blok bez "Name:" (np. sama linia z kreskami na końcu pliku) zostaje
    parents = {field(block, 'Parent') for block in parts}
    kept, removed = [], []
    for block in parts:
        name = field(block, 'Name')
        verts = field(block, 'NumVerts')
        anim = (field(block, 'Anim') or 'false').lower()
        empty = name is not None and verts is not None and verts.split()[0] == '0'
        if empty and anim == 'false' and name not in parents:
            removed.append(name)
            continue
        kept.append(block)
    return ''.join(head) + ''.join(''.join(block) for block in kept), removed


def main(source, target):
    total = 0
    for root, _, files in os.walk(source):
        for file in files:
            if not file.lower().endswith('.t3d'):
                continue
            path = os.path.join(root, file)
            with open(path, encoding='latin-1', newline='') as stream:
                text = stream.read()
            result, removed = strip(text)
            out = os.path.join(target, os.path.relpath(path, source))
            os.makedirs(os.path.dirname(out), exist_ok=True)
            with open(out, 'w', encoding='latin-1', newline='') as stream:
                stream.write(result)
            total += len(removed)
            print(f'{os.path.relpath(path, source)}: usunięte {len(removed)} ({", ".join(removed)})')
    print(f'razem usuniętych punktów: {total}')


if __name__ == '__main__':
    if len(sys.argv) != 3 or os.path.abspath(sys.argv[1]) == os.path.abspath(sys.argv[2]):
        sys.exit('użycie: wydanie_bez_punktow.py <katalog_wejsciowy> <katalog_wyjsciowy> (różne katalogi)')
    main(sys.argv[1], sys.argv[2])
