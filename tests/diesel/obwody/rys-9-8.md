# Rys. 9-8. Obwód sterowania styczników silników wentylatorów i sprężarki powietrza (ST43)

Źródło: DTR „Lokomotywy spalinowe serii ST43”, cz. 2, s. 249–251 (rysunek `rys-9-8.png`, opis 9.9.1
`9-9-1-styczniki-wentylatorow.png` i `9-9-1-obwody-wentylatorow-s251.png`, opis 9.9.2 `9-9-2-styczniki-sprezarki.png`); dane
styczników EP: cz. 1, s. 155 (PDF s. 157).

To pierwszy obwód do przepisania elektryki Rumuna ze schematów. Oznaczenia:
- **[pewne]** przeczytane wprost z rysunku albo z opisu;
- **[do sprawdzenia]** odczyt niepewny, do potwierdzenia z użytkownikiem albo z innym rysunkiem.

## Zasilanie

- Bateria akumulatorów 144 V: plus przewodem **515**, minus przewodem **50** (szczegóły na rys. 9-2). [pewne]
- **150**: wyłącznik samoczynny obwodów sterowania 25 A, z 515 na przewód **20**. [pewne]
- Przewód **20** → zamknięte styki **73b** → przewód **21** → zaciski c–f wyłącznika obwodu rozrządu **45a**. Z zacisku a
  wyłącznika 45a przewód **22** zasila wyłącznik wentylatorów 45c. [pewne, opis s. 251] Bez powietrza sterowniczego (73b
  odpadnięty) nie ma więc ani rozrządu, ani wentylatorów.
- Przewód 20 zasila też bezpośrednio przełącznik sprężarki 45b (s. 251). [pewne]

- **Przetwornica** (6.1.5, s. 146, `6-1-5-przetwornica.png`): silnik GCXe-32a 1,0–1,1 kW, 2200 obr/min, **135–170 V**,
  8,2–10,9 A, na wspólnym wale z prądnicą GNMe-32 0,71–0,78 kW, **24 V**, 29,7–32,5 A, regulator napięcia 161. Daje 24 V
  obwodów sterowania (m.in. +24 V przewodu 440a do wyłącznika 73). Zakres 135–170 V silnika to napięcie sieci 144 V: od samej
  baterii do ładowania z prądnicy pomocniczej. [pewne]

## Skrzynka sterownicza na pulpicie (rys. 6-25, cz. 1, s. 167, `6-25-skrzynka-sterownicza.png`) [pewne]

Sześć przełączników dźwigienkowych, od lewej:

| lokomotywy do nr 45 (a) | od nr 46 (b), m.in. 354 |
|---|---|
| Ogrzewanie i wentylacja (Wył./Zał.) | Ogrzewanie i wentylacja (Wył./Zał.) |
| Oświetlenie (Wył./Zał.) | Ref. światła czerwonego (Wył./Zał.) |
| Reflektor (Wył./Zał.) | Reflektory (Górny / Wył. / Boczne białe) |
| Wentylacja siln. trakc. (Wył./Zał.) = **45c** | Wentylacja siln. trakc. (Wył./Zał.) = **45c** |
| Sprężarka (Zał. ręczne / Wył. / Zał. samocz.) = **45b** | Sprężarka (Zał. ręczne / Wył. / Zał. samocz.) = **45b** |
| Obwód rozrządu (Wył./Zał.) = **45a** | Obwód rozrządu (Wył./Zał.) = **45a** |

- Klucz blokujący 1, obrót o 140° Odryglowane / Zaryglowane. Zaryglowany: listwa 2 blokuje nastawnik jazdy 41a, a listwa 3
  dźwigienki przełączników. Klucz to więc aktywacja kabiny.
- Do zrobienia w modelu kabiny: sprawdzić, czy wszystkie sześć dźwigienek i klucz są osobnymi submodelami (dziś w .mmd jest
  `sw-wentylatory` jako 45c).

## Elementy (legenda rysunku)

| oznaczenie | co to jest | gdzie | styki na rysunku (litery przy 88.1, 88/2 i 94 odczytane przybliżenie) |
|---|---|---|---|
| 6.1 | stycznik rozruchowy | szafa | h–g (bierny) w obwodzie cewki 94 |
| 41a | nastawnik jazdy (poz. 0, 1, 2 … 24) | każda kabina | k–g zwiera przy przejściu z 0 na 1 i zostaje zwarte do końca (wg użytkownika); wyjścia 34 (poz. 1) i 90 (od poz. 2) |
| 45a | wyłącznik obwodu rozrządu (Zał./Wył.) | każda kabina | a–f; dalej rys. 10-1, przewód 48 |
| 45b | przełącznik sprężarki S / O / R (samoczynnie / wyłączona / ręcznie) | każda kabina | a–d; przewody 32, 33 |
| 45c | wyłącznik wentylatorów silników trakcyjnych (Zał./Wył.) | każda kabina | a–f; przewody 56 (kabina B) / 55 (kabina A), 25 |
| 53 | stycznik pomocniczy PRACA – WYŁĄCZENIE | | ao–am na przewodzie 48 |
| 65 | przełącznik trakcyjny TRAKCJA – WYŁĄCZENIE – PRÓBA | | u–t (34 → 140, praca szeregowa), ad–ac (26 → 88.2, praca równoległa) |
| 66 | gniazdo sprzęgu sterowania wielokrotnego | oba czoła | przewody 25, 26, 34, 33, 48, 10, 50 |
| 73 | wyłącznik ciśnieniowy: wyłącza, gdy ciśnienie w przewodach sterowniczych spadnie poniżej 3,7 kG/cm² | | 3–4 w obwodzie +24 V (440a → 440b), rys. 9-2 |
| 73a | kondensator zwieracza | | |
| 73b | stycznik wyłączający minimalnego ciśnienia powietrza | | cewka u–v, styki 1–2, 3–4, 5–6, 7–8 |
| 75 | zwieracz przekaźnika | | |
| 87 | regulator pracy sprężarki | | 33–32 |
| 88.1 | stycznik pracy **równoległej** wentylatorów silników trakcyjnych | szafa | bierne o–n w obwodzie cewki 88.2; cewka zasilana przewodem 139 |
| 88.2 (88/2) | stycznik pracy **szeregowej** wentylatorów silników trakcyjnych | szafa | bierne n–o w obwodzie cewki 88.1; cewka zasilana przewodem 140 |
| 94 | stycznik silnika sprężarki | szafa | cewka i–k, styki m–l, a–b |
| 100 (×2) | wyłącznik ciśnieniowy wentylacji silników trakcyjnych (po jednym na wentylator) | kanały | szeregowo, przewody 114, 48a |
| 101.1 | lampka sygnalizacyjna wentylacji silników trakcyjnych | każda kabina | między przewodami 10 i 50 |
| 121 | przełącznik wentylatorów silników trakcyjnych LATO – ZIMA | przedział maszynowy, jeden na lokomotywę | c–d: przewód 90 → 26 (LATO); ZIMA: przewód 51 prosto na 34 |
| 150 | wyłącznik samoczynny obwodów sterowania 25 A | | |

## Sprężarka (opis 9.9.2, s. 251) [pewne]

1. 45b w położeniu **ZAŁ. SAMOCZ.**: bateria → przewód 20 → zaciski a–c 45b → przewód 32 → zamknięte styki regulatora **87**
   → przewód 33 → zamknięte styki bierne stycznika rozruchowego **6.1** → przewód 52 → cewka stycznika **94** → minus 50.
2. 94 załączony: styki a–b zamykają obwód napędu silnika sprężarki. Silnik sprężarki: Oerlikon 24-320, 2500 l/min, napięcie
   170 V (rys. 9-2 / s. 173). [do sprawdzenia: z jakiego obwodu idzie zasilanie silnika; blokada 6.1 sugeruje, że sprężarka
   może pracować z samej baterii przy stojącym dieslu]
3. W czasie rozruchu diesla sprężarka nie pracuje: styki bierne 6.1 są wtedy otwarte.
4. Ciśnienie w zbiorniku głównym osiąga maksimum → 87 rozwiera styki → sprężarka staje. Załącza 8, wyłącza 10 kG/cm².
5. 45b w położeniu **ZAŁ. RĘCZNE**: prąd z zacisku d prosto na przewód 33, z pominięciem 87.
6. Przewody 32 i 33 idą na gniazdo 66, więc w trakcji wielokrotnej 45b jednej kabiny steruje też sprężarką drugiej lokomotywy.
   [do sprawdzenia]

## Styczniki elektropneumatyczne (cz. 1, s. 155) [pewne]

- Załączane sprężonym powietrzem 5–6 kG/cm², wpuszczanym do cylindra przez zawór EP. Prąd zaworu przerwany → sprężyna otwiera
  stycznik.
- Stycznik rozruchowy: prąd średni ok. 1500 A przez ok. 15 s, maksymalny ok. 2000–2500 A, czas załączenia 15–30 s, zawór EP
  zadziała od 30–140 V, styki pomocnicze 3 czynne i 2 bierne.
- Stycznik główny silników trakcyjnych: 820 A ciągły, 920 A godzinny, 1350 A przy rozruchu (2–3 min), do 1000 V (przy ok.
  500 A), zawór EP 170 V, styki pomocnicze 3 bierne i 2 czynne.
- Wniosek: bez powietrza w przewodach sterowniczych styczniki rozruchowe nie załączą, więc diesel nie odpali.

## Brak powietrza sterowniczego (73, 73b) [do sprawdzenia]

- 73 rozwiera, gdy ciśnienie w przewodach sterowniczych spadnie poniżej 3,7 kG/cm². Wtedy przewodem 440a/440b (+24 V z rys.
  9-2) przestaje płynąć prąd do cewki 73b.
- 73b odpada i jego styki (1–2 itd.) odcinają przewód 21, czyli zasilanie 45a i obwodu rozrządu. Skutek: bez powietrza nie ma
  jazdy.
- 75 (zwieracz) z kondensatorem 73a: prawdopodobnie zwłoka, żeby krótki spadek ciśnienia nie wyłączał od razu.

## Wentylatory silników trakcyjnych (opis 9.9.1, s. 249 i 251) [pewne, poza zaznaczonym]

- W każdej kabinie jest wyłącznik **45c**, jeden na oba wentylatory. Wentylatory mają silniki elektryczne, łączone szeregowo
  (stycznik **88.2**, wolniej) albo równolegle (stycznik **88.1**, pełna wydajność). Rozruch wentylatorów zawsze idzie
  szeregowo.
- **Praca szeregowa:** bateria 515 → 150 → 20 → 73b → 21 → 45a (c–f, z zacisku a) → 22 → 45c (c–f, z zacisku d) → 55
  (kabina A; 56 kabina B) → nastawnik **41a** (k–g) → 34 (też na sprzęg wielokrotny) → 65 (u–t) → 140 → bierne o–n stycznika
  **88.1** → cewka **88.2** → jej styki własne albo opór → minus. Stycznik 88.2 załączony.
- **LATO:** praca szeregowa tylko na 1. pozycji nastawnika. Od 2. pozycji nastawnik odcina przewód 34 i podaje prąd na przewód
  90 → 121 (c–d) → 26 (sprzęg wielokrotny) → 65 (ad–ac) → bierne n–o odpadniętego już 88.2 → 139 → cewka **88.1** → 50.
  Wentylatory pracują równolegle. Bierne styki 88.1 i 88.2 blokują się wzajemnie.
- **ZIMA:** przewód 34 dostaje prąd prosto z przewodu 51 (z 45c przez 121, z pominięciem nastawnika), więc wentylatory
  pracują szeregowo na wszystkich pozycjach nastawnika.
- **Lampka 101.1** (w kabinie, „w przedziale sterowniczym”): gdy któryś z wentylatorów przestanie pracować, zwierają się styki
  jego wyłącznika ciśnieniowego **100** (w kanale wentylacyjnym silnika trakcyjnego) i lampka się zapala.
- **Bez wentylatorów:** zawór EP biegu jałowego silnika **69** (rys. 9-7) nie dostaje zasilania i diesel może pracować tylko na
  biegu jałowym.

Obwody główne silników wentylatorów (9.4.2, s. 228, `9-4-2-silniki-wentylatorow.png`):
- Silniki wentylatorów **90/1** i **90/2** zasila **wyłącznie prądnica pomocnicza 10** (na wale diesla): przy stojącym
  dieslu wentylatory nie pracują.
- Silniki szeregowo-bocznikowe: uzwojenie szeregowe wzbudzenia E–F i bocznikowe C–D, na wejściu bezpiecznik **141** i opornik
  wstępny **89a/1** (przewody 512, 542, 545, 547).
- **ZIMA (szeregowo):** 141 → 512 → 542 → 89a/1 → wirnik 90/1 → E–F → 545 → zamknięty stycznik **88/2** → 547 → silnik 90/2 →
  minus. Bocznikowe C–D z przewodu 542.
- **LATO (równolegle, poza pozycjami 0 i 1 nastawnika):** z przewodu 512 na oba silniki; 90/1 przez górny przewód 545 i styk
  d–c stycznika **88.1** do minusa 50; 90/2 przez styki b–a stycznika 88.1 i przewód 547 do minusa 50.
- Prędkość wentylatorów zależy od napięcia prądnicy pomocniczej, nie od obrotów diesla. Prądnicę pomocniczą trzyma regulator
  napięcia **AB4/0** na **175 V ±5 %** od biegu jałowego po maksymalne obroty (6.3.7, s. 165, `6-3-7-regulatory-napiecia.png`),
  więc przy chodzącym dieslu wentylatory kręcą się prawie stale: szeregowo (ZIMA, ok. połowa napięcia na silnik) wolniej,
  równolegle (LATO) z pełną prędkością. [pewne]
- Silnik wentylatora (6.1.1, s. 144, `6-1-1-silnik-wentylatora.png`): GCa 74-s, 4-biegunowy, wał wyprowadzony z obu stron na dwa
  wentylatory; **16,2 kW, 2450 obr/min, 170 V, 115 A**, obroty w lewo od strony komutatora. Praca równoległa (LATO) ≈ 2450
  obr/min. Szeregowo (ZIMA) każdy dostaje ok. połowę napięcia: ok. 1200 obr/min [szacunek: wentylator obciąża ∝ n², silnik
  szeregowo-bocznikowy, więc obroty ok. ∝ napięciu].
- Regulator przetwornicy **1B1/0** trzyma 24 V ±5 %. [pewne]
- Budowa regulatora (6.3.7, s. 163–165): elektromechaniczny, zespół obrotowy (cewka napięciowa i prądowa, moment ∝ kwadratowi
  napięcia) przeciw dwóm sprężynom, obrót do 60° przesuwa zwieracz po wycinkach stykowych i zwiera więcej lub mniej oporników w
  obwodzie wzbudzenia prądnicy. Tarcza aluminiowa w polu magnesów tłumi wahania, a sprężyna zwrotna pozwala na chwilowe
  „przeregulowanie” przy nagłej zmianie obciążenia. Dla symulacji: stałe napięcie z krótkim dochodzeniem po skoku obciążenia.
  [pewne; `6-3-7-regulator-napiecia-s163-164.png`, `…-s164-165.png`]

Do sprawdzenia:
- LATO, pozycja 0: według 9.9.1 wentylatory pracują szeregowo na pozycjach 0 i 1, ale według obwodu z s. 251 prąd idzie przez
  k–g nastawnika, które zwiera dopiero przy przejściu z 0 na 1. Czy w LATO na pozycji 0 wentylatory stoją?
- Zasilanie lampki 101.1 (przewody 10, 114, 48a, styki 53 ao–am): czy lampka świeci tylko z załączonym 45c / stycznikiem
  pomocniczym 53, czy zawsze, gdy wentylator nie daje ciśnienia (też przy wyłączonych)?

## Co jest w MaSzynie (gałąź `diesel-fizyka`, stan na 2026-12-12)

- `Switches: MotorBlowers=Common`: przełącznik wentylatorów w kabinie załącza oba (45c).
- `i-motorblowersoff:`: lampka świeci, gdy któryś wentylator nie pracuje (101.1, uproszczone).
- Brak: zależności od 45a i 73b, od nastawnika, przełącznika 121 LATO/ZIMA, dwóch prędkości (88.1/88.2).
- Wentylatory w .fiz mają od 2026-12-12 `MotorBlowersSpeed=-2450` (stałe obroty, jak LATO od 2. pozycji); wcześniej `1`, czyli kręciły się razem z dieslem. Według opisu to silniki elektryczne z
  prądnicy pomocniczej, w dwóch prędkościach (szeregowo / równolegle), więc to do zmiany. To, że bez chodzącego diesla stoją,
  się zgadza.
- `EmergencyContactor: Blowers=Yes` trzyma diesla na jałowym bez wentylatorów, co odpowiada zaworowi EP 69.
- Sprężarka: brak 45b S/O/R, brak blokady przez 6.1, brak zasilania z baterii przy stojącym dieslu.
- Styczniki rozruchowe: brak wymogu powietrza 5–6 kG/cm² do rozruchu i 73/73b przy 3,7 kG/cm².
