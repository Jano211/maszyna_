#!/usr/bin/env python3
"""Robi data/traction_lines.txt z wykazu sieci trakcyjnej PKP PLK (Regulamin sieci, zalacznik 2.12, plik xlsx).

    python3 tests/catenary/plk_lines.py zal_2.12.xlsx tests/catenary/data/traction_lines.txt

Opisy typow ("type") biora sie z dotychczasowego pliku wynikowego - mozna je tam poprawiac recznie."""
import os
import sys
import openpyxl

source, target = sys.argv[1], sys.argv[2]
sheet = openpyxl.load_workbook(source, data_only=True)['Załącznik 2.12 dane']
rows = list(sheet.iter_rows(values_only=True))
state = rows[1][9]
types = []
if os.path.exists(target):
    with open(target, encoding='utf-8') as old:
        types = [line.rstrip() for line in old if line.startswith('type ')]
lines = {}
for row in rows[7:]:
    if row[0] is None:
        continue
    number, name, track, start, end, kind, speed = (str(v).strip() if isinstance(v, str) else v for v in row[:7])
    number = str(number).strip()
    kind = 'none' if kind == 'niezelektryfikowana' else kind
    speed = str(speed).strip() if kind != 'none' and str(speed).strip().isdigit() else '0'
    spans = lines.setdefault(number, (' '.join(name.split()), []))[1]
    if spans and spans[-1][0] == track and spans[-1][2] == start and spans[-1][3:] == [kind, speed]:
        spans[-1][2] = end
    else:
        spans.append([track, start, end, kind, speed])
with open(target, 'w', encoding='utf-8', newline='\n') as out:
    out.write('// Typy sieci trakcyjnej na liniach wg PKP PLK (Regulamin sieci 2025/2026, zalacznik 2.12, stan na %s).\n'
              '// Plik robi tests/catenary/plk_lines.py z xlsx-a PLK; opisy typow mozna poprawiac recznie. Czyta go edytor (siec, strona Druty).\n'
              '// type <symbol> <opis>\n'
              '// line <numer> <nazwa>, pod nia jej odcinki: span <tor N|P> <km od> <km do> <symbol sieci albo none> <predkosc sieci km/h, 0 = brak>\n\n' % state)
    out.write('\n'.join(types) + '\n\n')
    for number, (name, spans) in lines.items():
        if all(span[3] == 'none' for span in spans):
            continue
        out.write('line %s %s\n' % (number, name))
        for span in spans:
            out.write('span %s %.3f %.3f %s %s\n' % tuple(span))
