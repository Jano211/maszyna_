# Sieć trakcyjna – remanent względem katalogów (2026-12-05)

Porównanie tego, co składa kod i dane, z kartami Kolprojektu 2003 (`z- KATALOG 1..4 -z.pdf`). Stary Kolprojekt 1973 (teowniki 01xx / 09xx)
nie był w tym przebiegu – jego skan nie dał się zOCR-ować (błąd PNG przy rasteryzacji); teowniki przechodziły klucz z Janem karta po karcie.

## Metoda

1. Tabele części kart: OCR po usunięciu linii tabeli (`inwentaryzacja/ocr2.py`, 300 dpi, tesseract), numer karty ze stopki. Wynik:
   `inwentaryzacja/ocr/tabele_k1..k4.txt` (część + ilości wg wykonań). OCR myli czasem `1` z `4`, ilości traktować ostrożnie.
2. Złożenia z danych: 1060 schematów złożonych solverem na słupie 1611-11 (`inwentaryzacja/dump_parts.cpp`, wynik `zlozenia_1611-11.txt`;
   4 schematy się nie składają na 1611-11).
3. Porównanie po rodzinach (4 cyfry) i po wykonaniach: `union.py`, `uvar.py` → `wynik_rodziny.txt`, `wynik_wykonania.txt`.
   Pominięte: słupy, fundamenty, mocowania 46xx (osobne karty), drobnica linek stawiana w scenie (6301, 6311, 5440, 6309, 5270, 6305, 5290),
   zestawy ramion Jana (62xx z 4110 / 4130 w modelu), linka uniwersalna 4490-00 (= 9811-1 / 9812-1).
4. Pokrycie kart: każdy numer z tomów 1, 2 i 4 szukany w kodzie, danych i notatkach.

## Wysięgniki rurowe 07xx, 10xx–12xx (237 kart z OCR, 225 sprawdzonych)

Po rodzinach części złożenia zgadzają się z kartami poza poniższym.

| Co | Karty | Stan |
| --- | --- | --- |
| **Korki 6531** (karta 26-6531: wyk. 1 do rur Ø60, wyk. 2 do Ø38) – zaślepki wolnych końców rur | wszystkie 225 | **Uproszczenie.** Rury 6001 w modelach mają oba końce otwarte (pierścień 25/30 mm – sprawdzone w 6001-06); 6011 ma koniec zamknięty. 6002 / 6003 do sprawdzenia. Do zrobienia: korek w modelach rur albo model 6531-01/02 stawiany przez solver |
| Uchwyt liny 4140: karta **4140-2** (L70–150), u nas **4140-01** (L70–120) | 218 | Uproszczenie: jest tylko model -01. Na karcie 30-4140 oba wykonania wyglądają tak samo (-2 cięższy o 0,05 kg) – praktycznie niewidoczne |
| Izolator 7010: karta **7010-2**, u nas **7010-01** | peronowe 1031–1046 | Uproszczenie: modelu 7010-02 nie ma. Do sprawdzenia, czym się różni wyk. 2 (karta 7010 w tomie 5) |
| Ramiona 104x wyk. 2: karta 6205-1 / 6205-2, u nas 6204-02 | 1041–1043 | **Decyzja Jana** (generator: 6205 nie pasuje do stałego 4250-4 – błąd katalogu) |
| Rura górna: karta 6002-(n+1), u nas 6003-(n+1) z głowicą 4500 | 0710–0715, 0790–0795, 1002–1005, 1012–1015 | Do weryfikacji na rysunkach kart (6002 = odciąg ukośnika nieprzechylnego, 6003 = wysięgnik rurowy specjalny) |
| Końcówka 4400: u nas jest, na karcie brak | 1085, 1111, 1112, 1114–1116, 1118 | Do weryfikacji (OCR mógł zgubić wiersz) |
| Końcówka 4400: karta 4400-7, u nas 4400-02 | 1113, 1117 | Do weryfikacji |
| Nakładka 6314 (wieszak ślizgowy) | 1175, 1176 | Brak modelu i obsługi |
| 4527 (najpewniej OCR 4520-7) | 1251, 1270 | Do weryfikacji |
| 1130: na karcie 4240 i 6201, u nas inny zestaw ramion | 1130 | Do weryfikacji |
| Długości rur 6001 o jedno wykonanie dłuższe niż na karcie | 1064–1066, 1213 | Solver dobiera rurę z zakresu – sprawdzić, czy nie wychodzi poza kartę |
| Drobne różnice wykonań: 4280-7 → 4280-04 (1288), 4500-2 → 4500-01 (1099), 6007-7 → 6007-02 (1251, 1271), 7100-2 → 7100-01 (1005) | pojedyncze | Do weryfikacji, część może być błędem OCR |
| Zacisk 5640-1 (odciągi pośrednie) | 0315, 0316, 0325, 0326 | Brak modelu (MODELE.md F) |

## Karty z katalogu, których nie ma ani w kodzie, ani w danych

| Grupa | Karty | Uwagi |
| --- | --- | --- |
| Sieć nad rozjazdem krzyżowym 1:9/300 (sieć skompensowana 10 z 10) | 0081, 0082, 0083, 0085, 0086, 0088, 0089 | Zespoły specjalne nad rozjazdami krzyżowymi |
| Tablice / zestawienia | 0009 (wysięgniki obrotowe), 0035 (przęsła pochyłe), 0041 (przerwy międzysekcyjne), 0091, 0092 | Do przeczytania – mogą zmieniać dobór, a nie geometrię |
| Kotwienia | 0422 (ciężarowe, ciężary żeliwne, bez izolacji), 0442 | 0422 – sprawdzić, czy nie pokrywa go inny wpis urządzenia |
| Tereny górnicze | 0473–0476, 1682, 1684, 1981, 1989, 3833, 3837, 3839 | Odłożone (STAN: „tereny górnicze po modelach”) |
| Konstrukcje mocujące wysięgnika nieprzechylnego | 0502, 0503 | Mocowania (tom 1 s. 05xx) |
| Pozostałe zespoły tomu 1 | 0585 | Do przeczytania |
| Iskiernik J-250 | 0832 | Na liście „czego nie ma” |
| **Połączenia elektryczne szyn** (spawane, z tulejką zaciskową: międzytokowe, międzytorowe, rozjazdów) | 0841, 0843, 0844, 0845, 0851 | Łączniki szyn – widoczne przy torze, dziś nic |
| **Uszynienia indywidualne konstrukcji** prętem Fe albo kablem YKY 1 kV do szyny S49 / S60, pojedyncze i podwójne | 0861, 0862, 0863, 0864, 0865, 0867, 0868 | Każdy słup połączony z szyną – dziś jest tylko uszynienie grupowe |
| Inne z tomu 2 | 0881, 0892, 0893, 0895, 0896 | Do przeczytania |
| Głowice fundamentowe ze studzienką | 1361, 1363, 1364, 1365 | Fundamenty wylewane są tylko 1311 |
| Fundamenty prefabrykowane / palowe odmian A, P, B, C, K, R, T, W, fundament na nasypie | 1421, 1422, 1431, 1441, 1451, 1461, 1471, 1481, 1499 | Pod ziemią, z kabiny niewidoczne poza głowicą |
| Słupy kratowe trójkątne 10,3 / 9,8 m | 1603, 1607, 1608 | Brak modeli (STAN: ★ słupy 1601–1605) |
| Tablice ostrzegawcze przy drodze | 2240 | |
| Bramki: dźwigar 11,0 m, element 3060 | 3013, 3060 | Dźwigary środkowe 3011–3014 na liście „czego nie ma” |

## Uszynienia i przewody wzmacniające – drobnica i przyłącza (stary Kolprojekt cz. 1 + nowy tom 2)

| Co | Karty | Stan |
| --- | --- | --- |
| Połączenie przewodu wzmacniającego AFL 95–185 z siecią dwuprzewodową | stare 23-0621 (lina 95 / 120), 23-0622 (lina 70); kolprojekt1.pdf s. 216–217 | Kształt jak 0650 (wpis `connection … 0650 <sekcja AFL>`); od 5.12 zaciski wg kart: 5400-6 ×2, 5590-1 / -2, 5630-5 / -8 (+ 6306-9). **Modeli brak** – bryły zastępcze |
| Przyłącze uszynienia do słupa | nowa 13-0885: 5630-8, 6160-8, linka 9822-7 | Sama linka, bez zakończeń – modele 5630-8, 6160-8 |
| Podwieszenie liny uszynienia na uchwytach | nowe 0805 / 0806 / 0807: zacisk przelotowy 5160-9, taśma Al 9915-1 0,70 m | Zgodnie: 5160 jest w modelach uchwytów 6120 / 6130 / 6840, 5180 (końcowy) tylko na końcach sekcji. Brak taśmy Al |
| Kotwienie przewodu wzmacniającego | stara 23-0419 | Taśma Al i końcówka 5630-5 / -8 bez modeli |
| Uszynienia indywidualne słupów do szyny | nowe 0861–0868, stare 0821–0826 | Brak w kodzie; zaciski szynowe 5680, 5670, pręt Fe 5840, kabel YKY 5860 |

Szczegóły i konwencja punktów modeli: MODELE.md I i J.

## Założenia i uproszczenia opisane w kodzie i danych (stan 5.12)

Pełna lista: `grep -n -i "ZAŁOŻENIE\|ZALOZENIE\|na oko\|zastępcz"` w `world/catenary_*` i `tests/catenary/data/` (ok. 120 miejsc).
Najważniejsze, które czekają na papiery albo modele:

- Naciągi przewodów wzmacniających i lin AFL (400 daN) – w papierach brak.
- Przekroje / masy AFL i kabli LPN z katalogu ELPAR, nie z PKP.
- Lina kotwienia środkowego 9831-5 – promień 4,5 mm (przekroju brak).
- Kotwienie środkowe do dźwigara (0416): uchwyt 4590 i izolator 7150 jako bryły.
- Łącznik 0640: 1,5 m od słupa krzyżowego; kody sieci bez karty wg budowy.
- Odciąg podwójny 0321–0326: łącznik lin 0,9 m od słupa – z rysunku na oko.
- Sieć 2C120-2C / -1: odstęp lin, Y, wieszaki jak w 2C120-2C-3 / -4.
- Stosy ciężarów sieci bez własnych danych (`network ... as ...` w traction_tensioners.txt).
- Wytarcie przewodu Djp, kolory miedzi, owinięcia i kutasiki linek, podkładka 6303-7 – na oko.
- Głębokość dźwigara 0,9 m (pas górny), półki ceowników nóg bramek 75 / 85 mm.

## Narzędzia

`tests/catenary/inwentaryzacja/`: `ocr2.py` (OCR kart), `parse2.py` (tabele z OCR), `dump_parts.cpp` (złożenia solvera – budować jak
`te` w build.sh, uruchamiać `dump tests/catenary/data/ <słup>`), `union.py` / `uvar.py` (porównanie). Surowy OCR (`t*.txt`) nie jest
w repo – `ocr2.py <pdf> <tag>` robi go od nowa w kilka minut na tom.
