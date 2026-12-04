# Sieć trakcyjna w exe – lista zadań

Stan na 2026-10-31, uzupełniane (bieżący stan i kolejność prac: PRZEKAZANIE.md, sekcja START TUTAJ). Kopia dokumentu Claude Docs „Sieć trakcyjna w exe – lista zadań”
(https://claude.ai/artifact/LboXDQjty15vbb7ieh8AUn) – Jan może odhaczać tam; przy zmianach przenosić tutaj.
Zestawienie z notatek w `tests/catenary/*.md` (PRZEKAZANIE, KONCEPCJA, KONCEPCJA_EDYTOR, BRAMKI, KOTWIENIA, GLOWACKI,
ROZSZERZANIE) i z pracy nad kotwieniami 23–24.10.
Modele do zrobienia (od A do Z, stan 16.11): MODELE.md; zasilanie (odłączniki, odgromniki): ZASILANIE.md.
NOWE 16.11 (do zrobienia): zwisy na skośnym dźwigarze w edytorze; zasilanie (podstacje, odłączniki ze stanem, odgromniki; przełączanie
odłącznika po wyjściu z kabiny); odciągi prętowe słupów kotwowych; iskiernik J-250 na końcu sekcji uszynienia.
NOWE 17.11: [x] wysięgniki zagnieżdżone na jednym zwisie (tryb eksperta; niesprawdzone w exe); [ ] odciąg na przewodach idących do kotwy
oraz odciąg od słupa przez przewody do kotwy dalej do przęsła docelowego (PRZEKAZANIE.md, 17.11).

Jan 2026-10-24 13:24: „do żadnych złożeń na ten moment nie mam uwag” – złożenia wysięgników (rurowe, teowniki) i
założenia przy nich uznane za przyjęte (odhaczone niżej).

## Przegląd

Wysięgniki i katalog kart są kompletne. Najwięcej otwartej roboty jest w kotwieniach: czekają na modele i mocowania do
słupów. W edytorze zostały przypadki szczególne.

| Obszar | Stan | Najbliższy krok |
| --- | --- | --- |
| Wysięgniki rurowe (07xx, 10xx, 11xx, 12xx) | Wszystkie karty tomów 2–3 w danych, składają się solverem z klocków; Jan bez uwag | — |
| Teowniki (01xx, 09xx) | 356 schematów, klucz bez uwag; Jan bez uwag | — |
| Słupy i mocowania | 1701, 1665–1667, 161x, słupy bramek, zwisy 4850 | 1711 do `traction_supports.txt`; miejsca słupów (szlak / równia / peron) |
| Edytor sieci (F6) | Słupy, dobór karty, łańcuchy, bramki, parasole, kopiowanie, przechyłka | Przejrzeć w grze odsuw na przechyłce |
| Typy sieci | 15 symboli z `traction_layout.txt` mają pliki | Rozstrzygnąć tablicę wieszaków 11 czy 1 dla C120-2C / C95-2C |
| Kotwienia ciężarowe (0461) | Solver, temperatura, edytor, stan sieci, kotwienie do istniejącego słupa | Prowadnica 5070-2 + 5080-1, mocowania do słupów (0455) |
| Kotwienia stałe, środkowe, rozdzielone, szeregowe | Nie zaczęte | Po mocowaniach do słupów |
| LPN-y i linie wzmacniające | Odłożone (brak dokumentacji) | Wrócić, gdy Jan znajdzie karty |

## Zrobione – druty, wysięgniki, słupy

**Druty i przęsła (od 11.10)**

- [x] Fizyka liny nośnej z wieszakami, Y jako jedna lina przez podporę, przęsło bez wieszaków do kotwy (`catenary_solver`)
- [x] Typy sieci z plików `traction_<symbol>.txt`, bryły drutów z bliska, materiały miedź / mosiądz / aluminium w trzech stanach
- [x] Dwie liny nośne (2C120-2C-3/-4), rozstaw drutów 8 cm, Y tylko przy obu sąsiadach z Y
- [x] Przęsło jako `node traction … type <symbol>` (stare exe pomija słowo)

**Solver wysięgników**

- [x] Składacz z klocków (`assembly`) zamiast osobnych solverów; 11xx zgodne z dawnym solverem co do bitu (14 670 przypadków)
- [x] Wysięgnik na słupie: mocowania 4610/4620/4630 z danych, `mount_max`, zbieżność słupa, tyły opasek
- [x] Zestawy ramion na gotowo (6201–6209, 6212, 6203-11) i wsporniki 4240/4250/4260/4280/4290 z regulacją
- [x] Rodziny A–J z KONCEPCJA.md: przechylne, nieprzechylne, sama lina (100x/101x, 129x), dwie sieci (102x), peronowe (103x/104x), lina z ramionami (105x/125x/127x), sieć wewnętrzna (106x/108x), rozjazdowe (109x, 1099), 117x/118x, 120x/128x, 126x, 1267–1269, 1287–1289
- [x] 07xx niskie i wysokie (070x–079x, 90 schematów), `tube_steps` / `tube_prefer`
- [x] Teowniki ze starego katalogu: wszystkie karty 01xx i 09xx (356 schematów), klocki `tee`, `tee_bar`, siodło, węzły 4350/4360/4370/4380
- [x] Izolatory 25 kV (`insulators 25`): podmiana izolatorów, dobór rur i obniżanie zaczepu ukośnika
- [x] Parasole (`umbrella`): wspólne mocowania 4640/4650/4660 i mieszaniec 4670
- [x] Dystanse LOD części nadawane przez exe (20/40/100/300/400 m, znikanie 400/500 m)
- [x] Linki o innej grubości (`model`, `girth`), `pointx`, `radius` części

**Słupy i dane**

- [x] Słupy 1701, 1665/1666/1667 z fundamentem 1492, kratowe 161x (16 wpisów) z palami 1491–1493
- [x] Podział danych: generowany `traction_cantilevers.txt`, ręczne `traction_supports.txt` i `traction_catalog.txt`
- [x] Katalog konstrukcji dla edytora: kategorie, grupy, rodziny, dobór karty z pasma A, grupy słupów
- [x] ROZSZERZANIE.md: co zmieniać gdzie, zasady, sprawdzenie przed commitem
- [x] Sceneria próbna `td_katalog` (wszystkie schematy w rzędach) i `td_wys` / `td_wys25` (69/69 bez uwag)

## Zrobione – edytor sieci i bramki

**Edytor (pole pracy Sieć trakcyjna, F6; strony Słupy / Bramki / Druty)**

- [x] Klik przy torze stawia słup z wysięgnikiem; lico od osi toru, H, odsuw, wykonanie, izolatory 25 kV
- [x] Dobór karty z pasma A (karta 23-0007), katalog kategorii / grup / rodzin, teowniki do wstawiania
- [x] Suwaki na żywo dla zaznaczonego słupa, własna hk, kopiowanie ustawień na sąsiednie słupy, własne cofanie
- [x] Zygzak „Na zmianę” z regułą trzech z rzędu; na łuku (R < 4000 m) odsuw na zewnątrz, co najmniej 0,40
- [x] Odsuw na przechyłce od pochylonej osi toru (karta 23-0007), przechyłka w podpowiedzi (24.10)
- [x] Sprawdzanie rozpiętości przęseł z tablic (43-0002, a = 2√(2Rz), stary katalog 66/72/80 m)
- [x] Betonowe 1701/1711 przy rozjeździe: czerwone podświetlenie i błąd (`no_switch`)
- [x] Szablony rozjazdów w edytorze torów: R190 1:6,6, R190 1:7,5, R500 1:12, R500 1:14
- [x] Narzędzie sieci wydzielone do `editormodecatenary.h/.cpp` (przebudowa jednego pliku)

**Łańcuchy i przęsła**

- [x] Wpis `chain` w pliku sieci; przęsła robione przez exe, łączone z resztą sieci przy wczytaniu i na żywo w edytorze
- [x] Stawianie łańcuchowe, „Rozwieś druty do innego słupa”, sklejanie łańcuchów
- [x] Edycja całego łańcucha: typ sieci, materiał, stan drutów, zasilacz, napięcie
- [x] Poprawka przęseł rozjeżdżających się po zmianie sąsiadów (`catenary_span_refresh`)

**Bramki (BRAMKI.md)**

- [x] `mast` (38 słupów 30xx/31xx), `beam` (dźwigary E90…E385), zwisy 4850-1…5 jako „pływające słupy”
- [x] Bramki wieloprzęsłowe (słup wspólny stawia przęsło o najniższym numerze), pojedyncze elementy dźwigara 3017–3025 i 1910
- [x] Wysięgniki wprost na słupach bramek (mocowania wyk. 04, `below_beam` 0,15)
- [x] Edycja bramki: dźwigar, poziom, obrót, prostopadle do toru, lico od toru, przeciąganie wzdłuż toru, tekstura

**Typy sieci i konwersja**

- [x] Dopisane C95-2C, YpC120-2C, YpC95-2C, YC120-2C, YC95-2C, SKB70-C (stary katalog 13-0002)
- [x] Pierwsza konwersja scenerii: Częstochowa (`cze_nowa*.scm`, 1021 podwieszeń bez uwag), narzędzia w `tests/catenary/konwersja/`

## Zrobione – kotwienia (23–24.10)

Urządzenie naprężające 23-0461 (rolki równoległe 1:4, ciężary żeliwne + Ø306) składa się w exe i w edytorze. Naciągi z
dźwigni zgadzają się z kartą 0002 dla typów 3, 4, 10 i 26. Szczegóły: KOTWIENIA.md.

**Fizyka i dane (`world/catenary_tensioner.*`, `data/traction_tensioners.txt`, test `tt`)**

- [x] Tablica montażowa 0011-1 liczona ze wzoru 13-0011 (b, s od temperatury i odległości od kotwienia stałego); 0011-6/-7/-8 jako przesunięcia
- [x] Dźwignia 6406: otwory z modelu, podział naciągu momentami; otwory na druty po właściwej stronie (poprawka 24.10)
- [x] Lina 1:4 o stałej długości w −25…+40 °C; ucha 4490-02 (`rope_eye 4490-02 0.205`) na obu końcach
- [x] Lina jako bryła proceduralna (24.10 po południu): rura 12 mm (`rope_diameter`), 8 ścianek, łuki na rolkach co 5°, bez łączeń; stal (`catenary_rope_metal`); rysuje ją z bliska przęsło dochodzące do kotwienia (`catenary_span_attach`, uchwyt `solid.rope` w obu rendererach). Model 4490-01 nieużywany. Z daleka (poza zasięgiem brył) liny nie ma; bez typu sieci w przęśle – też nie
- [x] Krążki rolek kręcą się (24.10): `pulley … sheave 4460-11`; 4460-01 = oś + krążek rowka A, 4460-11 = krążek B; obrót o przewiniętą linę od położenia przy +10 °C (ruchoma A 1×, stała A 2×, ruchoma B 3×, stała B 4× przesuwu rolki), wokół +Y urządzenia. Nakrętki osi kręcą się z krążkiem A – Jan: zostaje tak (bez dodatkowych submodeli)
- [x] Stos ciężarów: każdy kolejny obrócony o 90°, cztery wykonania kolorów, osobny kolor najwyższego, wysokie 6322
- [x] Pręty 6401/6402 z modeli, poprawka s na długość pręta, zabezpieczenie 4600 wyk. 1
- [x] Stan sieci: brakujące ciężary, wydłużenie od regulacji, ciężary na gruncie (sieć bez naciągu)
- [x] Kotwienia stałe 0403 (+ odmiany 10, 20, 32) i rolki szeregowe 0471 / 0480; wybór rodzaju w edytorze – KOTWIENIA.md
- [x] Kotwienie rozdzielone 0482 / 0486 (dwa stosy, ramy 5090, 5040-2)
- [x] Kotwienia stałe 0413, 0423; kotwienie środkowe 0406/0408 (bryły zastępcze zacisków), odległość kotwień ciężarowych od środkowego
- [x] Kotwienie środkowe 0418 i 0416 (25.10); modele 5560/5570/6410-05 zamiast brył (4.12)
- [x] Brakujące ciężary skracają sieć (sprężystość + zwis) i zmniejszają naciąg przęseł łańcucha (dopisek `tension`) – KOTWIENIA.md
- [x] Druty zaśniedziałe = stare złożenie: uchwyty krańcowe 5110 na przewodach

**Sceneria i edytor**

- [x] Wpis `anchor … endanchor`, `anchor_start` / `anchor_end` w łańcuchu, ostatnie przęsło bez wieszaków do dźwigni
- [x] Temperatura z `Global.AirTemperature`: suwak pogody w edytorze i komenda `settemperature` składają kotwienia od nowa
- [x] Przyciski „Zakotwij początek / koniec łańcucha”, kotwienie do istniejącego słupa (`on`), suwaki stanu i kolorów, usuwanie, cofanie
- [x] Wysokość rolek na słupie (`height`, suwak 5–9 m; ciężary przesuwają się razem z rolkami)
- [x] Łańcuchy do drutów (izolatory, śruby rzymskie, wyrównywacz, uchwyty) celują w ostatnie podwieszenie
- [x] Kotwienia składane przy wczytaniu po łańcuchach (`rebuild_chain`) i przy ruchu skrajnego podwieszenia
- [x] Gałąź `siec-radio`: sam kod exe sieci i radia, bez bujania, styków i plików md

## Do zrobienia – kotwienia

Najpierw prowadnica i mocowania do słupów, bo od nich zależy reszta. Kolejne rodzaje kotwień korzystają z tych samych mocowań.

**Kotwienie 0461 – dokończenie**

- [x] Konstrukcja osobno od urządzenia (24.10 wieczór, Jan): uchwyty 5100, prowadnica, pierścień i stos w układzie słupa (`structure_angle`; istniejący słup – oś prostopadła do jego wysięgnika, własny – w linii drutów), urządzenie od przegubu 4450 ciągnie do drutów; dolny uchwyt prowadnicy odwrócony o 180° (0455)
- [x] Brakujące ciężary / wydłużenie: mniejszy naciąg idzie do przęseł odcinka (`tension`), urządzenie liczy skrócenie; 31.10: przy kotwieniu środkowym tylko przęsła po stronie danego kotwienia
- [x] Prowadnica 5070-2 i pierścień 5080-1 (24.10, odcinek 2138): `mount` 5070 w `hole_1` uchwytów 5100 (dolny 5100-03/04 na 0,80, górny 5100-01/02 na 5,30), pierścień szeklą po osi prowadnicy 0,200 od osi stosu, 1,00 m nad spodem stosu – ustawia oś stosu 0,31 od czoła (pod rolką byłoby 0,27; lina schodzi 4 cm ukośnie). Bez uchwytów w danych słupa – bez prowadnicy i pierścienia. Do obejrzenia w grze. Do czego 5060-01 i 4480-01?
- [ ] Mocowania do słupa wg 33-0455: góra pod rolkę (4510-1/-2, 4520-3…-7, 4570-1, 5100-1/-2), dół pod prowadnicę (4520-1/-2, 4530-3, 4560-1, 5100-3/-4) – 5100 (słup 1611, wyk. 11/12) modele Jan robi 24.10; przypisanie reszty wykonań do słupów
- [x] Uchwyty 5100 wokół 4450 (24.10, odcinek 2138): na ścianach wzdłuż drutów, obrócone o 90° względem wysięgnika (Jan); śruby przez szerokość słupa (nowy klucz `width` słupa w traction_supports.txt: C120 0,12 … C200 0,20, karta 33-1611-E a), rozstaw śrub obejmuje bok kratowy; górny 5100-01/02 za `mount_top` 4450, drugi odwrócony za `mount_bottom`, tyły 05 za słupem; C120/C140 śruby 220 (wyk. 11), C160+ 260 (wyk. 12) – ZAŁOŻENIE. Czoło urządzenia liczone od połowy szerokości (wcześniej połowa głębokości – 5 cm za daleko). Test `tt`, `te`
- [x] 6411-01 – model jest, przekładka na sworzniu ucha przy pręcie (od 25.10)
- [ ] 4430-01 (`hole_1` −0,0747): ustalić, gdzie stoi
- [x] Stary izolator rolkowy **ESN-2025** (model `esn_2025`, hole_1 0,6004) zamiast 7150 (24.10, odcinek 2138): łańcuchy `messenger_old` / `contact_old` = ESN-2025 – 4420 – [wyrównywacz] – uchwyt, wprost w otworze dźwigni; wpis kotwienia `insulators new|old|messenger|contact`, bez wpisu – rolkowe na obu przy drutach zaśniedziałych; w edytorze lista „Izolatory”; test `tt`, `ts`; na G: traction_tensioners.txt 9593 B
- [x] Stan „przejściowe” – nowe złożenia (Jan 31.10; stare tylko „zaśniedziałe”)
- [ ] Łańcuch z ESN-2025 bez 4720 przed izolatorem (tak podał Jan) i uchwyt liny nośnej 5120 też w starym złożeniu – do potwierdzenia w grze
- [ ] Obejrzeć w grze: lina proceduralna (czy siedzi w rowkach), obrót krążków przy suwaku temperatury
- [ ] Obroty części po komplecie modeli (Jan powie, co stoi krzywo)
- [x] Dźwignia przechylona do kierunku drutów (24.10, odcinek 2138): staje prostopadle do wypadkowej z obu łańcuchów, uchwyt 4440 wzdłuż wypadkowej (tylko w płaszczyźnie urządzenia); typowo 0,3–0,5° (`lever_tilt`, test `tt`)

**Kolejne rodzaje**

- [x] Kotwienie rozdzielone (0457 Ø306, 0458 Ø400): dwa urządzenia, lina na 7,00 m, przewody na 6,30 m; 4470-4, 5090-2/-3, 5040-2/-3, 5080-2
- [x] Rolki szeregowe (0011-5…-8, 4460-2 + 4460-3, 4440-4/-5/-6, cięgło 4490-2, 4600 wyk. 2: 4600-03/-04/-05) i przebieg liny przez 4 rolki; Kolprojekt 2010 dla sieci 36/37
- [x] Kotwienia stałe (0403/0413/0423, 0404 przewodów, 0405 lin nośnych; sieci Y 36/37)
- [x] Kotwienie środkowe 0406/0408 (lina 9831-5, zaciski 1,00 m, V w połowie przęsła na linie liczonej jak przęsło; teowniki: obejma 4160 obok siodła) – 25/26.10
- [x] Kontrola 12° wysięgnika na skrajnych słupach kotwienia środkowego (31.10: uwaga w logu przy złożeniu)
- [x] Sieci bez danych w urządzeniach: `network <symbol> as <kod>` (YC95-2C, YC120-2C, SKB70-C, Yp) – 25.10, „na oko”
- [x] Kotwienie środkowe do dźwigara bramki (0416) i z jednostronną izolacją (0418)
- [x] Podniesienie drutu o 0,30 m na słupie, gdzie krzyżują się przęsła naprężenia (przycisk w panelu łańcucha, 30.10)
- [x] Przęsła naprężenia: wykrywanie + łączniki międzysekcyjne 33-0640 (proceduralnie) + `parallel` – 30.10, do sprawdzenia w exe
- [~] Izolatory sekcyjne (30.10: wpis, zasilanie, bryły zastępcze; brak modeli, iskier) PO ŚRODZIE (Jan 25.10 20:03: na środku przęsła, 3 modele, iskry; bez Movera) – Dwa typy: rolkowe (ESN-2025) i nowe na izolatorach żywicznych; przejezdne i nieprzejezdne (dwa izolatory jak na linie nośnej)

**Wizualizacja i czas**

- [x] Zaznaczanie i rysowanie kotwienia w oknie edytora (24.10, odcinek 2138): LPM na urządzeniu (od czoła słupa do rolki ruchomej albo kolumna ciężarów) zaznacza kotwienie i jego łańcuch (strona Druty, panel przewija do kotwienia), Del usuwa; obrys niebieski, z uwagami czerwony, niezłożone – czerwony słup z napisem (`catenary_anchor_shape`, `catenary_anchor_chain`, test `te`)
- [x] Obrót wysięgników od temperatury i odległości od kotwienia środkowego (31.10: obrót na zawiasie, końce przęseł za nim; bez kotwienia środkowego nic)
- [ ] Dobowy przebieg temperatury w scenariuszu
- [ ] Zerwanie kotwienia (przęsła liczone z zadanej długości drutu)

## Do zrobienia – edytor, przęsła, bramki

**Przęsła i łańcuchy**

- [x] Przęsła naprężenia: dwa łańcuchy na jednym słupie – `second_net` (30.10): 102x druga lina (2C: przewód B prosto między słupami B; sieci jednodrutowe: wire_b), 117x/118x i przerwy izolacyjne drugi przewód, 0120/120x przy sieciach jednodrutowych
- [x] Lina B przez wysięgnik samej liny na słupie AB – przycisk „Lina B przez wysięgnik samej liny” przy „Na drugiej sieci wysięgnika” (31.10)
- [x] Wstawianie słupa w środek łańcucha (24.10, odcinek 2138): słup postawiony pod przęsłem (punkt drutu do 1,5 m od linii przęsła, nie bliżej niż 2 m od jego końców) wchodzi do łańcucha między te dwa słupy, w pliku łańcucha; podgląd dwóch nowych przęseł; checkbox „W przęsła”
- [x] Łańcuch w panelu Słupy (24.10): ramka z tym, co zrobi następny klik, „Zakończ łańcuch (Esc)”, „Zakotwij tu i zakończ”; przy zaznaczonym słupie końcowym (albo poza łańcuchem) „Ciągnij łańcuch od tego słupa (C)” – też na stronie Druty; Esc przerywa też rozwieszanie i wybór słupa pod kotwienie
- [x] Rozstaw drutów 10 cm przy 6207/6208 przechodzący w 8 cm do pierwszego wieszaka (31.10: dopisek przęsła `spread start|end`, test `t`)
- [ ] Zygzak przy słupach po różnych stronach toru (liczyć po stronie drutu, nie do/od słupa) – niski priorytet
- [x] Wyciąganie liny nośnej na zewnątrz łuku (31.10: edytor przy stawianiu, tablica `curve_messenger` w traction_layout.txt – na oko 10/7/5/2/0 cm dla R 300/600/1000/2000/4000)
- [ ] Typ wieszaka (pojedynczy / podwójny, karty 0570–0579) w pliku typu sieci
- [ ] Sieć górska C120-2Cg (zmniejszone naciągi, Głowacki s. 360: tabela 11.46) – plik `traction_C120-2Cg.txt` z C120-2C po zmianie naciągów i `network … as` w kotwieniach; czeka na dokumentację z liczbami (OCR książki bez rezultatu, 31.10)
- [x] Głowica 4170 obracana w kierunek liny w przęsłach naprężenia (31.10, przy złożeniu; do obejrzenia w grze)
- [x] „Rozwieś druty”: kończy też Esc (24.10)

**Słupy i podwieszenia**

- [ ] 1711 w `traction_supports.txt` (dziś tylko w grupie `no_switch`)
- [ ] 1617 (fundament wylewany) – pominięty
- [x] Kilka podwieszeń na jednym słupie po tej samej stronie: wysięgniki rozstawione (0517–0519, konsola 4890), wysięgi pomocnicze 0167 na 4690, trzeci w osi słupa, `messenger_from`, uchwyt liny wyżej (`above_pole`) – 25/26.10
- [ ] 101x jako uchwyt liny wyżej – Jan sprawdza 27.10 (po poprawce keep_lifted)
- [x] 4690-04 dla masztów bramek 30xx/31xx (2026-11-19, `steady_console` w masztach)
- [x] Odsuw ±0,5 m (rozjazdy) – 26.10
- [ ] Skórka słupa (161x „white old” wymaga modelu z teksturą wymienną)
- [ ] Panel „Konstrukcje wsporcze”: lista słupów i mocowań, podgląd, „sprawdź” (solver na wszystkich kartach), zapis do `traction_supports.txt`
- [ ] Obrazki wysięgników w panelu (klucz `image` w rodzinie już czytany)
- [ ] Tytuły z (?) w `traction_catalog.txt` (07xx, 120x, 105x/125x/127x, 106x/108x, 012x–016x, 09xx) i miejsca słupów w grupach

**Bramki**

- [~] Półbramki (30.10: 1901 cztery wpisy z .inc, założenia do potwierdzenia) PO ŚRODZIE: `t_gantry` (T, dźwigary na dwie strony) i `semi_gantry`; 1901 – wymiary w .inc, gotowe modele (Jan 25.10); reszta (ESN-540, new_1901/1905/1906/1907) – parametry do ustalenia
- [ ] Dźwigary środkowe 3011–3014 i konsole regulacyjne, bramki > 34,9 m z klocków (tryb ekspert)
- [~] Zwisy 4840 (30.10) i ESN-544
- [x] Przesuwanie zwisu po dźwigarze przeciąganiem (30.10)
- [x] Wysokość wspólnego słupa zmieniona w jednym przęśle ma iść do sąsiedniego (30.10)

**Konwersja scenerii**

- [ ] Częstochowa: 28 słupów z A 3,6–4,9 m bez karty 11xx zostało po staremu
- [x] Dyrektywa `catenary` i wpisy sieci w scenerii biorą `origin` (31.10; zapis pliku sieci z edytora względny; konwersja Częstochowy do powtórzenia albo dyrektywa poza origin)
- [ ] Kolejne scenerie (narzędzia w `tests/catenary/konwersja/`)

## Do potwierdzenia przez Jana

Te rzeczy są w danych jako ZAŁOŻENIE albo czekają na obejrzenie w grze. Odhaczyć po sprawdzeniu.

**Do obejrzenia w symulatorze**

- [ ] Kotwienia po przebudowie exe: ucha 4490-02, łączniki 4720 w otworach 6406, łańcuchy pochylone do ostatniego słupa, suwak wysokości rolek, dźwignia przechylona, zaznaczanie kotwienia w oknie
- [ ] Odsuw na łuku z przechyłką (kierunek do środka łuku, wartość w podpowiedzi)
- [x] Teowniki: 09xx, 0177/0179/0197, 0180, dwie sieci 018x/019x, łuki 0137–0174, 0167/0169
- [ ] Przęsła łańcuchów po poprawce (linie i bryły nie naraz, nie rozjeżdżają się po edycji sąsiada)
- [ ] Bramka trzymana od toru przy przeciąganiu; mocowania wysięgnika na słupie bramki (depth = 2·offset)
- [ ] Łańcuchy: wstawianie w przęsło, ramka „Łańcuch”, C / Esc (24.10, odcinek 2138)

**Założenia w danych**

- [ ] Tablica wieszaków 11 czy 1 dla C120-2C i C95-2C; YC = krótka Y 10 m od 50 m
- [ ] Kotwienie: przebieg liny 1:4 (koniec przy rolce stałej, 4 żyły), grunt −0,50 m, odsunięcie ramion 4600 0,06 m, liczby 6323 = jak żeliwnych
- [ ] Miejsca słupów: 1701/166x/161x; fundamenty 303x -1…-4 (szlak / równia / peron)
- [x] Teowniki: odstęp sieci 0,30 i przewodów 0,08 w przerwach izolacyjnych, drugi przewód na łuku nietrzymany, hk przyjęte w 09xx, 4380 0,6 m od liny
- [x] 0180 wyk. 1 – czym mocowany do słupa (wyrzucony); 0194 – 6205-02 wisi 5,7 cm za nisko
- [x] 127x: para 6203-11 ±0,13 m / ±5° na próbę; 6206-11/-12 – kąty od Jana; 105x wyk. 2 na ruchomych ramionach
- [x] 1036 na 6010-3 zamiast 6010-1; 120x obejma 4210 w osi przewodu; hk 105x/125x
- [x] 0738/0748: odciąg 6002-09 nie sięga głowicy przy wysięgu ze środka pasma
- [x] 1012–1015 wyk. 1 nie składają się na niskich słupach (1666/1667/1701) – tak ma być?

**Modele do zrobienia (Jan 2026-10-31)**

- [x] 4530 (01–03 przody, 04 tył; dół prowadnicy na 1701: 4530-3 + 4530-4), 4560 (01 C240 … 05 C160, C140 jak C160; dół
  prowadnicy na nogach bramek, bez tyłu – śruby hakowe), 4570-1 (słupy przestrzenne: półbramki 1901, bez tyłu) – 2026-10-31
- [ ] Uchwyty kotwień **4580** – brakuje; nowe półbramki 190x czekają na opisy (wtedy też 4570)
- [x] Modele 4550-01…07 są (Jan 2026-11-01) + tyły: **4550-08 do 03, 4550-09 do 04** (przelotowe M16×240). 4550-05 jeszcze
  z teksturą na sztywno (Map siec_trakcyjna\siec) – Jan przeklika na -1. Do wpięcia razem z 0454 (po środzie).
- [x] (2026-11-19: `guide old` w kotwieniu, wsporniki wyk. 4–6; wyk. 1–3 czekają na słupy 150x/160x) Po środzie (Jan 2026-11-01): stare zamocowanie **0454** (tom 1 s. 111) jako opcja kotwienia ciężarowego – wsporniki 5060-1 ×2
  na uchwytach 4550, prowadnica z prętów 5050-1 ×8, góra 4510-1/4510-2/4520-3 (wyk. 1–3, słup zamknięty; 4550-1 + 4550-2),
  4520-4/-5 (wyk. 4–5, kratowy; 4550-5/-6 ×2), 4570-1 (wyk. 6, przestrzenny; 4550-7 ×2). Modele: 4550-1/-2/-5/-6/-7, 5050-1.
  4550 (tom 5 s. 34): kątownik 75 mm, fasolki 17 mm co 100; wyk. 1/2/7 zaczepy M16×60, 3/4 przelotowe M16×240, 5/6 hakowe M16×130.
- [ ] Konsoleta 4580 (regulowana): dwa modele – rama przy słupie skalowana wzdłuż wystawania (1 m, zero na licu) i przód stały
  (zero na styku z ramą); pole „wystawanie konsoli” przy wysięgniku

**Poprawki w modelach (Jan)**

- [ ] 4330-05: drugi pusty `eye` w miejscu `hole_1`; 4340-01: dwa `slide_horizontal_min`
- [ ] 6208-03: zdublowany submodel bez `_LOD`; plik 6506 nazywa się `6505-01.t3d`
- [ ] 4490-01: oś liny przesunięta o 1,4 mm w Y

## Do zrobienia – nietypowe z terenu (2026-11-19, „witam w GOP-ie”)

Konstrukcje niekompletne / porzucone / w przebudowie – mają się dać postawić w edytorze (tryb ekspert), bez karty wysięgnika:

- [ ] Zwisy bramek bez niczego (goły zwis na dźwigarze)
- [ ] Zwisy z samymi mocowaniami wysięgników (bez wysięgników)
- [ ] Zwisy z mocowaniami i wiszącym izolatorem / izolatorami (bez reszty wysięgnika)
- [ ] To samo dla słupów: same mocowania wysięgników; mocowania z wiszącym izolatorem / izolatorami
- [ ] Konsolety na słupach bez wysięgników – też z możliwością dołożenia mocowań i wiszących izolatorów
- [ ] Zwisy luzem (bez bramki): wstawiane w dowolnym miejscu i zachowujące się jak zwis bramki – pod mostami, wiaduktami,
      w halach peronowych, gdzie są przyspawane / przykręcone do obcej konstrukcji (model mostu / hali to zwykły node model)
- Ustalone (2026-11-19): izolator bez wysięgnika wisi swobodnie w pionie z ucha mocowania; do wyboru WSZYSTKIE izolatory;
  podpiąć pod ręczne składanie wysięgników (ten sam tok, nie osobna funkcja).

## Do zrobienia – zasilanie (plan w ZASILANIE.md)

- [x] A. Solver obwodu prądu stałego (`world/catenary_power`, test `tp`) – 2026-11-21
- [x] B. Nowa sieć w obwodzie (`world/catenary_power_scene`), stara po staremu – 2026-11-21, w exe niesprawdzone
- [x] H. Odgromnik 7310 na słupach (161x, 1701) – 2026-11-21, w exe niesprawdzone; punkt linki i plate na oko
- [ ] H. Odgromnik 7310-04 na dźwigarach bramek (pionowo od góry), 1711 i inne słupy, uchwyt równoległy na linie (model)
- [ ] C. Podstacje: kilka odpływów na jednym prostowniku (wspólny opór wewnętrzny), odłącznik zasilaczowy, uzależnienie
      współpracujących wyłączników (Głowacki s. 211), próba linii przed ponownym załączeniem; edytor (strona Zasilanie)
- [ ] D. Kabiny sekcyjne z wyłącznikami na odpływach (nastawy −20 %)
- [x] E. Odłączniki w obwodzie bez modeli (zamknięty / otwarty / uszyniony), wpis w pliku sieci, event `disconnector`, edytor przy
      izolatorach - 2026-11-21, w exe niesprawdzone
- [ ] E. Modele odłączników 0661-0677 z zamocowaniami 0541-0549, połączenia 0641/0643/0651, odłączniki między łańcuchami w edytorze,
      ostrzeżenie o sekcji bez zasilania, cofanie zmian
- [ ] F. Przewody wzmacniające i rozdzielcze jako gałęzie (dziś przewód wzmacniający nie zmienia oporu sieci)
- [ ] G. Awarie: zwarcie przez uszynienie, pantograf mostkujący przerwę (prąd wyrównawczy), zerwanie przewodu
- [ ] G. Ptak na odgromniku 7310 (2026-11-22): zwarcie przez rożki, łuk, wyłączenie sekcji i ponowne załączenie; losowo albo
      eventem; bez uszkodzeń izolatora; losowo tylko w zasięgu wzroku (1/1e6 na słup na sekundę, ~raz na 14 h, w eu07.ini), łuk 2–3 s, błysk i huk przy zwarciu, opalenie rożków tylko tanim shaderem (szczegóły w ZASILANIE.md, etap G; wymaga etapu C - wyłączniki z próbą linii)
- [ ] I. Podgląd w edytorze: sekcje wg zasilacza / napięcia
- [ ] Pantograf w miejscu na przęśle (dziś pobór w środku przęsła - przy 50 m bez znaczenia)
- [ ] Styk starej i nowej sieci w jednej scenerii: dziś granica obwodu (stara część po staremu) - zapytać, czy tak zostaje

## Do zrobienia – tereny górnicze: osiadanie i nadstawki (2026-11-21, „GOP”)

Mechanizm z terenu: teren osiada niecką razem z torem i konstrukcjami (osiada nierówno, obiekty stałe prawie wcale), tor jest
potem podbijany z powrotem do niwelety, a słupy i bramki zostają osiadnięte – sieć trzeba podnosić konsoletami / nadstawkami,
dokładanymi kolejno przy każdym podbiciu. Skutek widoczny z kabiny: niskie bramki, lina nośna tuż pod dźwigarem (bliżej niż długość
izolatora), przechylone słupy, wystające fundamenty. Przykład: podjazd na Muchowiec (Katowice).

ZACZYNAMY DOPIERO, GDY UŻYTKOWNIK DOSTARCZY MODELE (nadstawki, ew. słupy górnicze). Wstępna koncepcja – do ustalenia przy robocie:

- [ ] Osiadanie konstrukcji: przesunięcie słupa / bramki / masztu w pionie względem toru (dziś zero = główka szyny, bez wyjątków);
      fundament schodzi razem z konstrukcją, edytor pokazuje wartość, wysięgnik i mocowania liczą się od faktycznej wysokości
- [ ] Nadstawka jako model doklejany na wierzch słupa (osobny typ w traction_supports.txt): podnosi `top` i `mount_max`;
      możliwość kilku nadstawek jedna na drugiej; osobna tekstura (wymaga modeli)
- [ ] Walidacja odległości liny / przewodów od konstrukcji uziemionej (dźwigar, zwis, słup) – TYLKO ostrzeżenie, nigdy blokada
      (w terenie lina potrafi iść kilkanaście cm pod dźwigarem; minimum izolacyjne 3 kV ok. 0,07 m – GLOWACKI.md)
- [ ] Powiązać z przechyłem słupów w poprzek toru (już na liście) – na terenach górniczych przechyły są większe
- [ ] Z katalogu ESN (KATALOG_ESN_SPIS.md), na podkopy górnicze: słupy kratowe 577 / 578, odciąg prętowy 539, fundamenty pod
      odciąg 2613A; kotwienia 23-0477 / 23-0478 (uchwyty 4530 – brak modeli, KOTWIENIA.md); segment odciągu 23-1590 (MODELE.md)
- [ ] Konsoleta regulowana 4580 (już na liście, czeka na model) – główne narzędzie podnoszenia sieci na osiadłych słupach
- Do sprawdzenia: czy na terenach górniczych są jeszcze inne sposoby podnoszenia (przedłużki zwisów, przekładanie mocowań wyżej
  na tej samej konstrukcji) – zbierać ze zdjęć z terenu.

## Do zrobienia – rozbiórka: kotwienia (2026-11-24, Jan: „na jutro”)

- [x] Kotwienia łańcucha rozebranej sieci (2026-11-24, w exe NIESPRAWDZONE; szczegóły w PRZEKAZANIE.md): wpis kotwienia `dismantled intact|cut|looted|gone|construction`, `dismantled_weights guide|scattered`; bez wpisu wg łańcucha (wires - całe/ucięte losowo, looted - same uchwyty, poles - nic, construction - bez ciężarów). Wcześniej: `assemble_anchor` nie stawiał nic (znikało całe urządzenie). Jan: „jak nie ma nic, to też niedobrze”. Do wyboru na kotwieniu (wpis kotwienia, domyślnie wg stanu łańcucha):
  - kotwienie zostało całe (ciężary wiszą, lina i przewody ucięte tuż za przegubem / izolatorami – krótkie końcówki zwisające),
  - druty „jak nożem ucięte”, naprężacz spadł na ziemię: ciężary leżą na ziemi pod kółkiem / u stopy słupa, lina od kółka luźno zwisa (zwis do ziemi), końcówki drutów zwisają z przegubu,
  - rozkradzione: same uchwyty na słupie (bez ciężarów, kółek, lin – złom),
  - w budowie: kotwienie zamontowane bez drutów (ciężary podwiązane / na ziemi – do ustalenia z Janem)
  - [x] kotwienie środkowe na rozebranej linii (2026-11-24, w exe NIESPRAWDZONE): `middle_dismantled intact|cut|looted|gone|construction` we wpisie łańcucha, bez wpisu wg łańcucha (Jan: „tak jak mówisz, ale z opcją wyboru”)
  - [ ] odciągi sieci na rozebranej linii - razem z ogarnięciem odciągów (Jan 2026-11-24: „muszę je w końcu ogarnąć”); dziś na rozebranym łańcuchu znikają liny odciągu (przęsło-nosiciel nie ma dopisku `pull`)

## Do zrobienia – wysięgniki teowe: regulacje jak w rurowych (2026-11-24, niepilne)

- [ ] Zastrzały na teownikach (Jan 2026-11-24: „zastrzały na teownikach też są”; to chyba jedyny jeszcze niewykorzystany element) – karta, części i miejsce mocowania do ustalenia z katalogu (stary Kolprojekt, dział 0100), potem jak 6506 w rurowych (`link` w overrides, przełącznik w panelu)
- [x] „Poprawki z gruntu” dla teowników: ukośnik 6101 i pręty górne 4310 / 4320 z innego wykonania – 2026-11-24 (solver przyjmuje; sam ukośnik albo sam pręt - przechyla ukośnik do pręta z uwagą, w parze bez uwag)
- [ ] Przesunięte mocowanie górne / dolne (`stay_shift` / `strut_shift`) na teownikach: edytor ich nie pokazuje (karty 7/10/11/12xx), solver teowników je ignoruje (121-3 przy ±0,3 m składa się identycznie). Do ustalenia: czy po przesunięciu dobiera się inny teownik z rodziny, przestawia siodło / opaskę na ukośniku, czy jedno i drugie (Jan 2026-11-24: „chuj wie” - czeka na źródło)

## Odłożone i na później

**Odłożone decyzją Jana**

- [ ] LPN-y i linie wzmacniające: wysięgniki jako `scheme` z punktami `cable_1..3`, kable jako osobny wpis `cable` w pliku sieci, typy w `traction_cables.txt` – czeka na dokumentację
- [ ] Drugi typ peronowych (Bobry: dwie opaski na okrągłym słupie) – brak kart
- [ ] Obracanie zawiasu 4610-00 (wysięgniki „niegotowe” przy przebudowach); wysuw pręta 4620-00 zostaje 180 mm
- [ ] Izolatory plastikowe: osobna tekstura, tylko renderer z instancjonowaniem
- [ ] Renderer NVRHI (celowo nieruszany)
- [ ] Schodki zwisu na kratownicy dźwigara (co ok. 60 cm) – nie robimy
- Wyrzucone: zastrzał 4800, model 4340-01 (nie występuje w tabelach)

**Kandydaci z Głowackiego (do decyzji; bez automatów rozstawiających)**

- [ ] Domyślne lico słupa: przyciski 2,50 / 2,20 / 4,00 są; 4,00 przy rozjeździe samo (2026-11-07); szlak/stacja automatycznie – nie (Jan); powiększenie skrajni na łuku (tabela 15.21)
- [x] Ostrzeżenie, gdy przęsło przekracza rozpiętość dla odsuwów obu podwieszeń (współczynnik B 2,68 / 3,24 / 3,6 / 4) – 2026-11-07
- [x] Odciągi sieciowe (01.11): karty 0311–0314, 0321–0324 jako schematy `pulloff` na słupie, lina nośna wg całej rozpiętości, przęsła z `pull`. W exe niesprawdzone
- [x] Odciągi pośrednie / wielotorowe 0315, 0316, 0325, 0326 (01.11: `pull_from`, przycisk w panelu odciągu; w exe niesprawdzone)
- [ ] Modele: końcówka liny odciągowej na linie nośnej 6303-7, zaciski 5270-3, kausze 6301-3
- [x] Szablony przęseł naprężenia (31.10): wszystkie karty 0060, 0062, 0068, 0078 tomu 1 + 0060-36/37 (Kolprojekt 2010) w `traction_overlaps.txt`, w edytorze (strona Druty) wybór karty, LPM w miejscu K1 stawia całość; „izolowane” przy wstawianiu i potem w panelu łańcucha (`isolated start|end`). W exe niesprawdzone
- [ ] Szablony przęseł: odsuwy na łukach z tablic 0027-3 / 0027-10 (dziś z 0,20 na oko), kotwienia rozdzielone 7,00 / 6,30 (dziś jedno urządzenie na wysokości przewodów), modele izolatorów (bryły zastępcze)
- [x] Przęsła pochyłe (hk 1,70 ↔ 1,30) – sprawdzić liczenie wieszaków – solver OK, test w `t` (2026-11-07)
- ~~Walidacje peronowe (słup z odciągiem w peronie, skrajnia 3/4 m, słup ≥ 50 m za kozłem)~~ – NIE robimy (2026-11-07: budujący odróżni sam)

**Przed merge do mastera MaSzyny**

- [ ] Wyczyścić imiona i ścieżki prywatne w komentarzach: ok. 10 w `world/catenary_*`, ok. 150 w danych i generatorze
- [ ] Zdecydować, czy PRZEKAZANIE.md idzie do mastera
- [ ] `weatherwind` (wiatr przy ziemi z pogody, utilities/Globals.h) przełączyć na domyślnie wyłączony (Jan 2026-11-24: „przy PR-rze zmienimy na domyślnie wyłączony”) – zmienia wygląd istniejących scenerii
- [x] Dopisać do PRZEKAZANIE.md stan kotwień z 23–24.10 (2026-10-24: krótki wpis w START TUTAJ, szczegóły w KOTWIENIA.md i tu)
