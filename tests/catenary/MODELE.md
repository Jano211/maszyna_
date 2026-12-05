# Modele do zrobienia – sieć trakcyjna (stan 2026-11-19 wieczór)

Lista od A do Z: wszystko, czego kod albo dane wołają, a modelu nie ma (bryły zastępcze, pominięte części), plus to, co dojdzie
z zasilaniem. Sprawdzone z `G:\Maszyna2510\models\siec_trakcyjna\components` i `slupy` (16.11). Kopia na G: w
`models\siec_trakcyjna\MODELE_DO_ZROBIENIA.txt`. Odhaczać tu.
Oznaczenia: [ ] do zrobienia, [~] jest coś zastępczego / częściowo, [?] do sprawdzenia, ★ – najpierw (blokuje kod albo widać z kabiny).

## A. Tekstury i materiały
- [x] ★ Atlas `siec` (8k): warianty zużycia (Jan 4.12: są 4 warianty) – świeży / po paru latach / zgnity 10-letni / skrajnie zgnity 50-letni (dziś tylko
      new/used); przy okazji przepakowanie UV (wyrzucić z atlasu to, co poszło na własne tekstury) i maski z vertex colorów (mapa ID),
      żeby reimport siatki w Painterze nie rozjeżdżał masek.
- [ ] Nowa tekstura `odlaczniki_{new,used,old,extreme}` (+ normals): odłączniki, skrzynki napędów, konstrukcje pod odłącznik; później
      odgromniki, iskierniki. Części, które dziś są na atlasie `siec`, a mają iść też na odłączniki – kopie z własnym UV.
- [x] Izolatory plastikowe – 2026-11-28 jako -cro (7100/7010/7020/7040-cro) + 7600–7630, tekstura izolatory_1 (7600/7610/7620 zamienniki 7100/7010/7020; 7630 = żywiczny 7030, którego jeszcze nie ma; 7040-cro podwieszeniowy, nieużywany).
- [?] Słupy: warianty kolorów i zużycia wg ustaleń z 20.10 (161X szary/biały, reszta wg rodzin) – sprawdzić, co już jest.

## B. Słupy i fundamenty
Są: 1491–1493 (pale), 161x (1611/1613/1614/1617), 1665–1667, 1701, maszty bramek 303x/311x/312x, `slup_new_1901`.
- [ ] ★ 1711 (beton, dziś tylko w grupie `no_switch`) – też pod przewód wzmacniający (49xx wyk. 2).
- [ ] ★ 1601, 1602 (49xx wyk. 1), 1604, 1605 (49xx wyk. 2) – słupy, na które „właściwie” idzie przewód wzmacniający.
- [ ] Rodziny stare 150x i 160x (stare nietypowe konstrukcje, + ŻK / STŻ) – razem z fundamentami wylewanymi.
- [ ] Słupy wirowane ETG (strunobetonowe) – pod nie są już 6130-04/05 i 6131-04/05; mocowania na ETG.
- [ ] Dwuteowniki 166x – poza 1665–1667 (jeśli są inne wymiary).
- [ ] 1617 na fundamencie wylewanym (pominięty w danych).
- [ ] Fundamenty wylewane (3 stopnie brudu) do słupów nie-palowych.

## C. Bramki i półbramki
- [~] Nowe półbramki 190x (1905/1906/1907) – modele są; dane od Jana 2026-12-01: słup jak nowy 1901 (40×60, 1901 prześwit 7,75 m), prześwit 8,6 / 8,1 / 7,3 m,
      dźwigar 6,5 m - wysuw zwisu do 6,2 m, 10,2 m - do 9,9 m, zwisy 4850 (do wpisania w dane). ESN-540 – czeka na opis.
- [ ] Zwisy ESN-544; dźwigary środkowe 3011–3014 i konsole regulacyjne (bramki > 34,9 m).
- [ ] Stare bramki (stary Kolprojekt / ESN) – brak rysunków; wtedy warianty bramkowe przewodu wzmacniającego.

## D. Wysięgniki – drobnica
- [ ] Zaciski linek ramion 106x/108x na linie nośnej: 6301 / 6311 / 5440 (dziś linki kończą się w osi liny).
- [ ] 4580 konsoleta regulowana – dwa modele: rama przy słupie skalowana wzdłuż wystawania (1 m, zero na licu) + przód stały.
- [ ] 4570 do nowych półbramek 190x (czeka na opisy).
- [x] 4690-04 dla masztów bramek 30xx/31xx – 2026-11-19: `steady_console 4690-04` w masztach (model był).
- [ ] Mocowania wysięgników na słupach ETG (strunobeton).

## E. Kotwienia
- [x] 5050-1 pręt prowadnicy ciężarów ×8 (jest 2026-11-19, wpięty) (stare zamocowanie 0454, tom 1 s. 111) – 5060-01 i 4550-01…09 są.
      Model (2026-11-19, użytkownik): zero na pręcie; względem zera 5060-01 pręt stoi w (−0,1775; 0; +0,03) – trafia w pierścień
      i w środek obejmy (od strony −X, obrócony jak w modelu). Kod: ten punkt i obrót modelu obracane wokół osi Z 5060, 4 pręty co 90°,
      przesunięte o 45° od ucha 5060 (-X) – na karcie 0454 widać w rzucie 2 pręty, nie 3; w osiach przedni wchodziłby w ucho.
      Zdjęcia z terenu brak (szukane w GOP) – zmienić, jeśli się znajdzie.
- [~] Mocowania do słupa wg 33-0455 – przypisanie reszty wykonań do słupów: modele uchwytów są WSZYSTKIE (4510, 4520, 4530, 4560,
      4570, 5100); w danych są już wyk. 3 (1701), 4/5 (nogi bramek), 6 (1901), 7 (166x), 11/12 (161x). Brak tylko słupów: wyk. 1–3 to
      indywidualne słupy stalowe C140 / C160–180 / C200 (stare 150x/160x), wyk. 8 – dwuteowniki I220–240 (jeśli będą). Same dane, bez
      modeli uchwytów (2026-11-19).
- [ ] Kotwienie środkowe: zaciski 5560 / 5570 na linie nośnej i 6410-05 na przewodzie są (4.12); zostaje uchwyt 4590 (0416, do dźwigara bramki);
      obejma liny kotwienia na teowniku bez siodła (dziś drugi 4160-01).
- [ ] Uchwyty kotwień 4580 (wspólne z D).
- [ ] ★ Kotwienie słupów do ziemi = ODCIĄGI PRĘTOWE słupów kotwowych (tom 4 `z- KATALOG 4 -z.pdf` dział 1300–1599, strony PDF;
      stary `kolprojekt2.pdf` te same numery, s. 10–44):
      - odciągi: 33-1550 (s. 37) 35 kN – dwa pręty z nakrętką rzymską pośrodku, ucha M24 na końcach, góra 7,10 m nad fundamentem,
        w poziomie 8,10 m ±0,20 (ok. 41°), obejma na słupie wg szerokości a 210/310/410 mm (wyk. 1–3; 11–13 z tulejami izolacyjnymi,
        41–46 kg); 23-1540 (s. 36) to samo skrócone; 33-1560 (s. 38) 22 kN; 13-1570 / 13-1580 (s. 39–40) z izolacją 22 / 35 kN;
        23-1590 (s. 41) segment odciągu dla terenów górniczych; stary katalog: odciąg 3,5 T / 2,2 T (s. 31–32), górnicze (s. 43–44).
      - głowice fundamentu odciągu: 23-1321 jednoprętowy 45° (s. 7), 23-1322 jednoprętowy 60° (s. 8), 1331 dwuprętowy (s. 9),
        1341/1344/1345 słup i odciąg z rozporą (ceownikowy / bramka / przestrzenny, s. 10–12), 1381/1384/1385 ze studzienką (s. 17–19).
      - fundamenty: 1411 prefabrykowany fundament odciągu (s. 20), palowe odciągu 13-1495 BI-A / PI-K i 13-1497 BIII-A / PIII-K (s. 33–34).
      - Podział wykonań odciągów: 1 – słup stalowy indywidualny i bramkowy, 2 – żelbetowy, 3 – przestrzenny 400×600.
      Modele: pręt górny z uchem i obejmą (wg a), pręt dolny z uchem, nakrętka rzymska (albo całość + pręty skalowane), głowica
      i fundament odciągu. Kod: odciąg przy słupie kotwowym w przedłużeniu linii kotwienia (kierunek od łańcucha), długość z wysokości.
      2026-12-01: kod jest (bryły zastępcze, PRZEKAZANIE 21:30). Na 161x / 166x ucho wprost w otworze słupa (punkty `guy_N` w modelach
      słupów - Jan przy LOD-ach), obejma 1550 pod betony. Pełna lista modeli: arkusz „Sieć trakcyjna – modele do zrobienia”.
## F. Odciągi sieci (0311–0326)
- [ ] 6303-7 końcówka liny odciągowej na linie nośnej; 5640-1 zacisk (odciągi pośrednie); 5270-3 zaciski (razem z kauszą, po 2–3,
      jak na gruncie); 6301-3 kausza; w 0326 dodatkowo 6301-1, 6303-1, 6311-1 ×2.
- [x] Lina odciągowa Cu 35 (9811-3) – 2026-11-20: bryła proceduralna w kolorze przewodów (użytkownik), model zbędny. 9811-1 (0326) – to linka (rodzina 9811 to linki; w 1081 jedna 9811-1 2,40 m), rysuje ją kod jak 9811-3 – model
      niepotrzebny (2026-11-19).

## G. Przęsła: skrzyżowania, łączniki, izolowane przęsła naprężenia
- [ ] ★ 5380-1 zacisk ogranicznika 0561 (skrzyżowania nad rozjazdami, dziś prostopadłościany) – odcinek przewodu robi kod.
- [ ] Łącznik międzysekcyjny 33-0640: zaciski 6605 (liny nośne) i 6601 (przewód jezdny) – te same pójdą do połączeń przez odłącznik (K).
- [x] Izolowane przęsło naprężenia (0060/0062/0078): 2026-11-19 – 7150-01 z 2× 5120-01 w każdym przewodzie i każdej linie, 2 m od
      słupa krzyżowego, z przerwą w przęśle (użytkownik: „chyba będzie spoko”). Modele są.
- [ ] 0331 / 0333 ograniczniki uniesienia (tom 1 s. 79–80, przeczytane 2026-11-19):
      - 33-0331 „ograniczenie uniesienia sieci”: cięgno min 3,40 m – 4420-1, 4720-1 ×3, 7020-1 ×2 (izolatory na obu końcach), linka
        9811-3 3,50 m z kauszami 6301-3 ×2 i zaciskami 5270-3 ×4, pośrodku 6313-3 (osłona?). Brakuje modeli: 6313-3 (+ 6301-3, 5270-3
        jak w F). Reszta jest.
      - 33-0333 „ogranicznik uniesienia sieci”: zderzak 4970-1 (rura 1200 mm nad przewodem, poziomo) skręcony na sztywno z izolatorem
        7010-1, ~380 mm od mocowania; u góry płaskownik z dwiema fasolkami do konstrukcji (mostu). Brakuje modelu 4970-1 (z płytą
        mocującą?) – 7010-01 jest. Kod: wstawianie pod konstrukcją nad przęsłem (jak zwisy luzem z ZADANIA.md).

## H. Izolatory sekcyjne
Są: 7500-01, 7500-02, 7230-01, 7210-01, 7150-01, 5120-01 (użytkownik 16.11: „tyle wystarczy + linki”).
- [ ] 7510 (karta 0440) – pominięty, brak modelu.
- [x] Izolator żywiczny w sieciach z dwiema linami nośnymi (32, 35) – 2026-11-19: 7150 z zaciskami 5120 w obu liniach (kod; linki
      podwieszające przy górnej). W exe niesprawdzone.

## I. Uszynienie
Są: 6120-01/02/04/07/08, 6130-00…05, 6131-01…05, 6132-01, 6840-01, 5180-04/07/10 (wire_1..4).
- [ ] ★ Iskiernik niskonapięciowy J-250 (karta 53-0831; „ogranicznik niskonapięciowy” na końcu sekcji): 7350-1 iskiernik +
      6333-2 uchwyt (wyk. 1 beton) / wprost na stali (wyk. 2), 5680-1 zacisk szynowy; linkę 5850 (Cu 50 w izolacji) zrobi kod.
      Słupek 6351 – gdy iskiernik nie na słupie.
- [ ] Stare uszynienie grupowe ESN 2130 (przykręcane do słupa, bez 6120 – osobna rodzina uchwytów), uchwyty na bednarkę – NA KONIEC.
- [ ] (remanent 2026-12-05) Przyłącze 13-0885 uszynienia do słupa: 5630-8 zacisk / końcówka Cu-Al, 6160-8 końcówka do lin AL120 / AL150
      (karta 16-6160, tom 5), linka 9822-7 – dziś sama linka AFL 95 bez zakończeń. Konwencja punktów jak 6601 / 6605: zero w osi przewodu,
      „wire_1” = otwór / tuleja na linkę.
- [x] (remanent, sprawdzone 2026-12-05) Podwieszenie liny uszynienia na uchwytach 6120 / 6130 / 6840 (karty 0805 / 0806 / 0807): zacisk
      przelotowy 5160-9 siedzi w modelach uchwytów (geometria wokół punktu "wire" / "line"); 5180 (zacisk końcowy) tylko na końcach sekcji
      (0491–0493, kotwienie 0419). Brakuje tylko taśmy Al 9915-1 0,70 m pod zaciskiem – może ją owinąć kod.
- [ ] (remanent) Uszynienia indywidualne słupów do szyny (nowe 0861–0868, stary Kolprojekt 0821–0826): zacisk szynowy 5680-1 / -2 / -7,
      5670-1, pręt Fe 5840-1 / -2 albo kabel YKY 5860-1 / -2 – kodu jeszcze nie ma (INWENTARYZACJA.md).

## J. Przewód wzmacniający
Są: 4910–4950, ESN-2141/2510/2635A, 0301-05…091.
- [x] 5180-04 zacisk końcowy dla AFL95 (kotwienie 23-0419) – model 2026-11-28, w danych: AFL95 → 5180-04, AFL120/185 i L185 → 5180-07, AFL240 → 5180-10 (nowy model, ZAŁOŻENIE wg numeracji).
- [ ] Końcówka 5630 i taśma (kotwienie 23-0419).
- [ ] (remanent 2026-12-05) Połączenie przewodu wzmacniającego z siecią – stary Kolprojekt 23-0621 (lina 95 / 120) i 23-0622 (lina 70),
      kolprojekt1.pdf s. 216–217; nowy katalog tego nie ma. Kod: wpis `connection … 0650 <sekcja AFL>` (ten sam kształt), od 5.12 z tymi
      zaciskami – bez modeli bryły zastępcze, z modelem stawiane jak 6601 / 6605 (zero w osi przewodu / liny, „wire_1” = tuleja na linkę):
      5400-06 zacisk na przewód jezdny (BN-65/9317-08, 2 szt.), 5590-01 (lina 70) / 5590-02 (lina 95 / 120) zacisk na linę nośną
      (BN-66/9317-38), 5630-05 (AFL 70–120) / 5630-08 (AFL 150–185) zacisk Cu-Al na przewodzie AFL; przy AFL 150–185 końcówka rurowa
      6306-09 (BN-73/9317-32) na linie L185 i blacha Cu-Al 9918-3 30 × 100 × 0,5 pod zaciskiem. Linki: L95 9812-6, przy wyk. 8 / 9 dodatkowo
      L185 9812-9 z przewodu do liny nośnej (kod rysuje dziś jedną linkę L185).
- [ ] Słupy 1601/1602/1604/1605/1711 (B).

## K. Zasilanie – odłączniki, odgromniki, połączenia (ZASILANIE.md)
Minimum na start (żeby odłącznik działał i był widoczny):
- [ ] ★ Odłącznik razem z izolatorami LWP 8-24 (7200) i wspornikami 4820 jako jeden model, noże osobnym submodelem (obrót przy
      otwieraniu): wersja 7420 (sekcyjny) i 7430 (ze stykiem uszyniającym).
- [ ] ★ 4750 konstrukcja pod odłącznik – na początek na słupy ceownikowe (wyk. 1), potem bramki (4/5), przestrzenne (6),
      dwuteowniki na palach (7…).
- [ ] ★ 7460 skrzynka napędu ręcznego z korbą / dźwignią jako submodelem (w nią się będzie klikać) + 4790 konstrukcja pod skrzynkę.
- [~] 6116 drążek napędowy – zrobi kod (rura), 4770 prowadnice drążka – na start bryły.
Później:
- [ ] Napęd silnikowy ONS-1: 7470 + 4811 łącznik + 4780 konstrukcja; 6861 korba ręczna.
- [ ] Odgromnik rożkowy 7310-1 (rożki w V na izolatorze, belka na słupie) + uchwyty równoległe na linie nośnej 5560-5 / 5500-6 /
      5570-6 / 5550-5 (wg liny L70…L150); linkę 9812-6 zrobi kod.
- [ ] Połączenia przez odłącznik (0641) i z przewodem rozdzielczym 3 kV (0650–0656): zaciski 6601-1/-2, 6605-6/-8, końcówki 6316-9,
      6306; linki i mostki zrobi kod.
- [ ] Podstacja (model w scenerii – może istniejący).
- [ ] Połączenie odłącznika z uszynieniem 5880 (linka L50 – kod).

## L. Poprawki w istniejących modelach
- [x] 4330-05: drugi pusty `eye` w miejscu `hole_1`; 4340-01: dwa `slide_horizontal_min` – poprawione (sprawdzone 2026-11-19).
- [x] 6208-03: zdublowany submodel bez `_LOD` – poprawione (2026-11-19).
- [ ] 4490-01: oś liny przesunięta o 1,4 mm w Y (model nieużywany – lina proceduralna).
- [x] 4550-05: tekstura na sztywno → `Map: -1` – poprawione (2026-11-19).
- [x] 6506: na dysku tylko 6506-01.t3d, starego 6505-01 już nie ma (2026-11-19).
- [?] 4270-01/02: zero w osi liny odciągowej, lina wzdłuż Y modelu (tak przyjęte w kodzie).

## M. Odłożone
- LPN-y (linie potrzeb nietrakcyjnych) – modele mocowań na słupy ETG może; LPN ze Strunobetu niepotrzebny.
- Linie WN/SN/nN obok sieci (kolejny temat po sieci): wydzielić izolatory od słupów w t3d i ustawić pivoty jak w sieci.
- Drugi typ peronowych (Bobry: dwie opaski na okrągłym słupie) – brak kart.
- Wysięgnik składany ręcznie „jak pizza” (sieć zlikwidowana / w budowie) – kod, modele te same.
