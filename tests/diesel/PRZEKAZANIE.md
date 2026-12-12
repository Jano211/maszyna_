# Rumun (ST43 / 060DA): zrzutka do nowego czatu (2026-12-12)

Repo `Jano211/maszyna_`, gałąź `diesel-fizyka`. Notatki i skrypty z tego folderu nie idą do PR-a.

## Stan gałęzi
- `3562ad8` model silnika (`DieselModel:` w .fiz), `091b4a2` postój/awaryjny jałowy/wykolejony, `c5976a0` olej + panel, `06f7bc0` `OilGrade=`
- `cf01ff0` dźwięk silnika gra też powyżej ostatniego sampla (`engine:` w .mmd, Chunkrange bez limitu)
- `eaa8f6e` dym spalin z modelu (`gfx.smoke.exhaust`, domyślnie wyłączony), spalanie oleju (`OilBurnt()`), zużycie silnika (`Wear=` 0..1)
  - dym: cząsteczki dziedziczą prędkość pojazdu, opór 1,2/s ku wiatrowi zamiast starego hamowania pionu i dryfu, wypór g·ΔT/T słabnący exp(−wiek); kolor z chwili wylotu: szara mgiełka #8C8F94, kolor szablonu od sadzy, niebiesko-biały #A6B5CC od zimnego oleju (<50 °C) i spalanego oleju (od 5 % paliwa, pełny przy 25 %); bufor GPU bez zmiany układu (wolne pola w); CPU i GPU, ogl46 i vk14
  - zużycie: pierścienie do 7× oleju (więcej na jałowym), −12 % pracy tłoków; panewki −35 % ciśnienia oleju; zajechany ST43: 1345 kW, 8,6 kg/h oleju na jałowym, 0,24 MPa przy 750
  - 8 testów modelu przechodzi z GCC (7 starych + zużyty silnik); reszta zmienionych plików przechodzi `g++ -fsyntax-only`
- test w grze 2026-12-11 (exe z ~22:25): dźwięk nad 750 działa, olej (ciśnienie, spalanie) działa; dym szary na jałowym (olej z `Wear=0.5`), czarny tylko śladowo przy turbolagu
- kolejny commit (po teście): kolory dymu i tuning, `Turbo=no`, mocniejsze `Wear=1` — **nie przetestowane w grze**
  - kolory: czysty #9A9C9E (cieńszy, krycie od 0,08), sadza stała #2E2A26 (zamiast koloru szablonu), zimny silnik biały #D8D8D4 (paliwo), olej niebieski #A6B5CC; biały i niebieski osobno, na GPU spakowane w state.w (biały w 255-tych w części całkowitej, niebieski w ułamku)
  - widoczny dym od lambdy 2,5 (`smokeLambda`, tylko wygląd, spalanie bez zmian): na pełnej mocy lekka mgiełka, sadza ok. 0,1
  - `Turbo=no`: doładowanie 0, ogranicznik (Rumun go ma, DTR s. 59–65) przycina dawkę: ok. 1060 kW przy 690 obr/min, sadza 0,48 przy LambdaLimit 1,6 (więcej przy 1,3)
  - `Wear=1`: olej ×21, kompresja −30 %, ciśnienie oleju −60 %: 1045 kW, 26 kg/h oleju na jałowym (więcej niż paliwa), 0,09 MPa na jałowym — tuż nad wyłącznikiem 0,083, gorący olej może go wyłączyć
  - 10 testów modelu przechodzi z GCC, zmienione .cpp przechodzą `g++ -fsyntax-only`; shadery nie sprawdzone kompilatorem
  - wypchnięte jako `5229c4e`; w .fiz `Wear=0`
- commit „dane z papierów” (lokalny, **nie przetestowany w grze**): ochrona doładowania z rys. 11.19 Bonty (`BoostProtection=`, `RackZero=`, `RackNominal=`; bez nich stary `LambdaLimit`), zawór przelewowy oleju 3,8 kG/cm² (`OilReliefPressure=`), termostat oleju 89 °C → jałowy (`OilIdleTemperature=`, powrót 4 K niżej, szacunek), zimny start (`StartTemperature=40`: poniżej rozrusznik musi grzać cylindry, 2 K/s przy obrotach jałowych, strata w 60 s, szacunek: 11 s przy 35 °C, 28 s przy 25, 87 s przy 5, 200 s przy −5, przy −15 nie odpala), `ExhaustTemperature=600` przed turbiną (komin ok. 470 °C, dym liczy wypór z komina)
  - przebieg na nominał z krzywą: listwa idzie z doładowaniem, pełna moc po ok. 25 s; `Turbo=no` trzyma listwę na S_R 4 (ok. 45 % dawki)
  - 13 testów przechodzi z GCC; wypchnięte jako `d97d660`
- commit „regulator i wiatrak” (lokalny, **nie przetestowany w grze**): histereza ochrony doładowania 0,7 S_R (`BoostProtectionHysteresis=`), olej regulatora (`GovernorOilPressure=0.177`: zawór 1,8 kgf/cm² z obiegu silnika, pompa pomocnicza liczona jako pracująca z silnikiem, gdy jest niskie napięcie i nie jest wyłączona; bez oleju serwo zamyka paliwo), wiatrak chłodnicy z termostatem proporcjonalnym (`WaterCoolingRange=` w `Engine:`, żaluzje otwarte przy 0,15 obrotów wiatraka, szacunek z ciśnień); w .fiz ST43 `WaterCoolingTemperature=60 WaterCoolingRange=10 WaterShutters=Yes` (było 75, wiatrak włącz/wyłącz)
  - masy wirnika prądnicy GCE 1100/10 nie ma ani w DTR, ani u Bonty (silnik bez wody i oleju 21 000 kg) — `ShaftInertia` dalej szacowane: typowe prądnice 1200–1350 kW mają J ≈ 400–600 kg·m², na wale korbowym ×1,44² = 830–1250, domyślne 1000 mieści się
- PR #768 (obwód główny ST43, miloszunio) zmergowany do `diesel-fizyka` (z nim cały ówczesny staging): obroty liczy `DieselModel:`, potem `DieselTorqueModel`, potem rampa; z obiema sekcjami regulator wzbudzenia z #768 czyta listwę naszego modelu (`RackFor`, `IsBoostLimited`), a silnik bierze obciążenie z jego prądnicy; po pullu potrzebne `git submodule update --init` (nowy `ref/meshoptimizer`), CMake od nowa
  - 15 testów przechodzi z GCC
- commit „dym przy zgaszonym” (`dc67a91`, wypchnięty): bez paliwa komin nic nie wypuszcza (wcześniej zgaszony zimny silnik kopcił na biało)
- commit „kocioł Vapor”: `HeaterOwnPump=Yes` (własna pompa, nie pali się bez pompy wody lokomotywy, palnik tylko z termostatu 35/45 °C), `HeaterPower=` w jednostkach modelu chłodzenia (straty modelu ok. 6 j./K, więc 300 zamiast 37 kW; 25→40 °C ok. 40 min przy 0 °C); paliwa kotła nie liczymy (diesel nie ma zbiornika w symulatorze)
- commit „straty i blokada”: `HeatLoss=` (straty na postoju kW/K, ST43 0,3) + `HeatKFE=0.2` + `HeaterPower=36.6` (prawdziwe 37 kW): 25→40 °C ok. 3 h przy 0 °C, stygnięcie 80→40 ok. 6 h; `physics.heaterpower` w eu07.ini mnoży grzanie; blokada startu od zimnej wody (flaga PA z WaterMinTemperature) nie dotyczy `DieselModel:` — zimny odpala po dłuższym kręceniu (StartTemperature), blokują tylko flagi przegrzania
- wentylatory silników trakcyjnych ST43 (DTR cz. 2, 9.9.1): bez nich silnik tylko na jałowym (to robi EmergencyContactor Blowers=Yes z PR #768 — u Pola od poz. 4 znika samo wzbudzenie, wg DTR powinien trzymać jałowy); w kabinie brak przycisku: jeden wyłącznik 45c (w każdej kabinie, rys. 9-8; „45e” było pomyłką) ma włączać oba (MaSzyna ma osobno przednie/tylne, Shift+N/Shift+M); kontrolka 101.1 = wentylator stoi (wyłącznik ciśnieniowy w kanale), nie „wyłączone”; do zrobienia: przypisać 45c w kabinie, dopisać wentylatory do pomocnika (lista uruchamiania), sprawdzić AI; stycznik awaryjny trzyma jałowy, aż nastawnik wróci na 0 (np. przewód główny < 1 bar przy ruszaniu)
- OCR polskiego DTR ST43 cz. 1 i 2 (skany `E:\SYF\INNE\PDF\PDF Kolej`) był robiony w czacie, tekst nie jest w repo; tam też są ST44 cz. 1, 2, schematy i Vademecum (skany bez tekstu)

- commit „zbiornik, wentylatory, dymy” (2026-12-12, **nie przetestowany w grze**):
  - wentylatory: `Switches: MotorBlowers=Common` (jeden wyłącznik na oba), w .fiz `MotorBlowersStart=Manual`; w .mmd `sw-wentylatory` przepięty z `motorblowersalloff_sw:` na `motorblowersfront_sw:` (Shift+N i Shift+M włączają oba); pomocnik i AI: jeden krok „Switch on motor blowers” (polskie tłumaczenie do `lang/pl.po` w SVN); kontrolka 101.1 nie zrobiona (`i-motorblowers:` świeci, gdy oba chodzą); test w `test_st43.cpp` tylko sprawdzony składniowo
  - zbiornik paliwa (`physics/components/fueltank.h`): w `Engine:` `FuelCapacity=4090 FuelAuxCapacity=240 HeaterFuel=5.5` (`FuelTransfer=` domyślnie 1000 l/h, szacunek); pompa przetłaczająca chodzi z pompą paliwa i dolewa pomocniczy z głównego, silnik i kocioł biorą z pomocniczego; pusty → silnik staje (log), nie odpala, kocioł nie zapala; na starcie pełne; snapshot `fuelmain`/`fuelaux`; licznik paliwa silnika z `DieselModel:` (FuelFlow)
  - pływak: `animfuelgauge: <submodel> <x|y|z> <kąt pusty> <kąt pełny>` w `models:` .mmd, liniowo od paliwa w głównym; kontrolki w kabinie nie ma (wg użytkownika); w modelu jeszcze nie ma submodelu, więc wpisu w .mmd nie ma
  - dawka rozruchowa: `StartRack=1.0` w `DieselModel:` (szacunek): do 90 % jałowych rack omija ochronę doładowania, przy pierwszych zapłonach sadza ok. 0,8 przez ok. 1,5 s, potem jałowy bez przerzutu
  - dymek kotła: `heatersmoke: smokesource_vapor 0.55 4.25 -3.0` w `models:` .mmd (lustro wydechu silnika w poprzek, prawdziwe miejsce nieznane), szablon `data/smokesource_vapor.txt` (cienki, szary #96989C) — dymi, gdy pali się palnik
  - poprawka (2026-12-12 wieczór): przy odpaleniu najpierw gęsty biały (niespalona dawka do 0,15 jałowych cała, od 0,75 nic, szacunek), potem siwy i czarny bliżej 350; kontrolka `i-motorblowersoff:` (101.1, świeci, gdy wentylator stoi), w 10 .mmd `i-motorblowers: wentylatory` → `i-motorblowersoff: wentylatory`
  - wpis node: parametr `D` po kropce przy sprzęgu (jak `B…`, `TA`): `W` zużycie silnika, `F` paliwo w głównym, oba w %, np. `3.DW50F60`; pomocniczy zostaje pełny (nie przetestowane w grze)
  - wszystkie 5 .fiz i 10 .mmd na G: zapisane i sprawdzone po zapisie, plus `G:\Maszyna2510\data\smokesource_vapor.txt`
  - 20 testów modelu i zbiorników przechodzi z GCC, zmienione .cpp przechodzą `g++ -fsyntax-only`

- elektryka ze schematów — DECYZJA 2026-12-12: logika lokomotywy w **Lua** (piaskownica `scripting/luasandbox.*`), w exe tylko fizyka i interfejs; spis aparatów szafy i submodeli modelu w `tests/diesel/obwody/szafa-6-7.md`; nowy model Rumuna będzie miał więcej guzików (m.in. wyłączniki samoczynne); pierwotny wpis:
- elektryka ze schematów (pomysł 2026-12-12): rozpisany pierwszy obwód — `tests/diesel/obwody/rys-9-8.md` (wentylatory, sprężarka, styczniki EP, 73/73b), z oznaczeniem, co pewne, a co do sprawdzenia; rozważana architektura: logika lokomotywy w skrypcie (Lua w istniejącej piaskownicy albo WASM), w exe tylko fizyka i interfejs — pilot: obwód rozruchu i sprężarki; nic jeszcze nie zaczęte

## Budowanie (ważne)
- zawsze `build-gl46`, nigdy `build`: `cmake -S . -B build-gl46 -DUSE_LTO=OFF -DWITH_TESTS=OFF`, potem `cmake --build build-gl46 --config Release --target eu07 --parallel` (z konsoli GitHub Desktop)
- `build-gl46/` nie jest w `.gitignore` (jest tylko `build/`), więc „Discard all changes” w GitHub Desktop zjada `CMakeCache.txt` i .obj z `build-gl46` — tak się stało 2026-12-11, trzeba było budować od zera. Zaproponowane dopisanie `build-gl46/` do `.gitignore`, bez odpowiedzi
- w czacie nie było powłoki na komputerze z grą (tylko kopiowanie plików); commity szły przez klon w chmurze i push, pull w GitHub Desktop; przy pullu odrzucać tylko pliki z commita, nie wszystko

## Dane gry (lokalnie, nie SVN)
`G:\Maszyna2510\dynamic\pkp\st43_v1`, prawdziwe definicje to 5 plików, reszta to `include`:

| plik | czym się różni | dołączają go |
|---|---|---|
| `060da.fiz` | oświetlenie 144 V, bez SHP | `060da2.fiz` |
| `060da_278.fiz` | inny hamulec (MaxASBP 1.25, opóźnienia), L=17.4 | `060da_354_old.fiz`, `060da_403.fiz` |
| `060da-297.fiz` | SHP, oświetlenie 110 V | — |
| `st43-272.fiz` | bez SHP, inny rozstaw osi | — |
| `st43-r004.fiz` | SHP, oświetlenie 110 V | `060da-149.fiz`, `060da-2335.fiz` |

W linii `DieselModel:` wszystkich pięciu: `TurboLag=5 Wear=0`, nowe klucze z commitów „dane z papierów” i „regulator i wiatrak” (wartości jak w `docs/diesel-model.md`). Do testu dymu w `eu07.ini` (profil): `gfx.smoke.exhaust yes`.

## 12LDA28
- dwie rzędowe szóstki w jednym bloku, dwa wały, przestawione o 60° (wał do wału na przekładni głównej 1:1.44); 750 obr/min to obroty wałów (zgadza się z widmem sampli)
- jeden wydech, jedno turbo
- każdy rząd pali co 120°, razem równo co 60° (6 zapłonów na obrót); składowe co 3. rząd w nagraniach = rzędy brzmią inaczej (wydech, odległość mikrofonu), stąd charakterystyczne „pierdzenie”
- po podgrzaniu (40 °C wody, bez tego nie odpali) pali od pierwszego obrotu, więc wypadające zapłony na zimno u Rumuna mało sensowne; kręcenie bez zapłonów tylko przy pustym układzie paliwowym / odciętym paliwie — nie ma takiego nagrania
- stopień sprężania i fazy rozrządu: do oszacowania (brak w papierach)
- papiery (źródła w `docs/diesel-model.md`): DTR Gronowicz/Obremski 1975 (zdjęcia stron), Bonta 2003 (PDF, rumuński), SBZ 1960 (najstarsze, doładowanie 1,75 abs pomijane), instrukcja ICL Softronic, „Ghid de depanare” (skan, rozdziały awarii — do „awarii z przyczyn”), 5305lt.org.uk (Class 45: 12LDA28-B, LAG 46-20)
- turbo LAG 46-20: 10 300–14 200 obr/min, max 15 000, 13 000 m³/h, 600 °C na wlocie, 760 kg; regulator: zrzut obciążenia ≤814 obr/min, wyłącznik nadobrotów 890 ± 10
- brak koła zamachowego, rolę pełni wirnik prądnicy głównej — jego masy brak (do `shaftInertia`)
- wiatrak chłodnicy hydrostatyczny: <60 °C stoi, 60–70 °C termostat, żaluzje 0,7→2,7 kgf/cm², potem wiatrak do maksimum; pompa PH25
- histereza ochrony doładowania (0,7 S_R) i wymóg ciśnienia oleju regulatora (SBZ) niezrobione

## Dźwięk z sampli (`dzwiek/`)
- sample w `G:\Maszyna2510\sounds` (listing urywa się na 2000 plikach, przed `697_…`; nazwy brać z .mmd)
- `697_st43-idle-1..4` (44 kHz, 3,5–7,7 s): naprawdę 352, 496, 592, 723 obr/min (etykieta „750” to 723); 350 bardzo powtarzalny (64 %), reszta mniej (zmienność spalania)
- `20786_st43-idle-1..6` (22 kHz, 2–3 s, inny mikrofon: −4..7 dB basu, +5..7 dB średnicy): ok. 434, 532, 584, 595, 611, 713; odsłuch: 2, 3, 4 brzmią spoko, 5 i 6 słabo; po wyrównaniu korektorem (`eqmatch.py`) różnica ~1 dB
- starty: `697_st43-start`, `24150_st43_start`, `4135_st43_start`, `4198_st43-333-start`, `20786_st43-idle-start`; podziału na rozrusznik / kręcenie / zapłon nie ustalono
- metoda (`synth.py`): cykl 720° dzielony na 12 kawałków po 60°, TD-PSOLA — kawałki grają w naturalnym tempie, przesuwane w czasie na zadane obroty, rezonanse zostają; kolejne prawdziwe cykle, nie średnia; sample mieszane równą mocą; test tożsamości 0,9999
- odsłuch: synteza brzmi dobrze; problem: słychać przejścia między samplami (inny charakter pierdzenia w każdym nagraniu); zgranie cykli (`align.py`) daje niewiele, wąska strefa przejścia (±20 obr/min) pomaga; wariant z 3 samplami (352, 595, 723) w `variant3.py`; nie oceniono jeszcze, który lepszy
- skrypty mają ścieżki z czatu (`/mnt/user-data/uploads/...`, `/home/claude/snd`) — do poprawienia przy użyciu

## Engine Simulator (`enginesim/`) — ODŁOŻONE (2026-12-11)
- właściwy: `C:\Program Files (x86)\Steam\steamapps\common\Engine Simulator Playtest` (dostęp patrona); `Downloads\atg-engine-sim-ui-v0.1.0-alpha.5_b29` to sama piaskownica brył, bez silników
- silnik = scena JSON (`fileVersion` 5): `model` (specyfikacje), `state`, `reset`; części: Component (drzewo parent/children, `type`: 0 Assembly, 1 Instance, 2 AttachmentPoint, 3 RigidBody, 4 RigidBodyElement, 5 GasReservoir, 6 Tube, 7 Valve, 8 SparkSource, 9 EngineController, 10 Connection), `detail` → id w liście specyfikacji danego typu; stan: `Component::Instance` mapuje komponent → id stanu
- pliki pisać z wcięciem 4 i CRLF, bez notacji wykładniczej (`fmt.py`)
- rury = solver gazu 1D (`dx`, `area` na komórkę), zawory `s` 0..1, cylinder = GasReservoir spięty z tuleją (AP 4), komorą (AP 6) i tłokiem (AP 6); port komory (AP 11) łączy zawór dolotowy, wydechowy i świecę (AP 14)
- sterownik: max 8 cylindrów — 24 wyjścia w trójkach (port 3k świeca, 3k+1 i 3k+2 zawory), `firingAngles` po jednym na trójkę, w kątach wałka rozrządu (90° wałka = 180° wału); czyta czujnik kąta na wale (wejście AP 13)
- spalanie tylko iskrowe (płomień), brak parametrów spalania w pliku (SparkSource i GasReservoir mają puste specyfikacje)
- `single_cylinder_engine.json` to mechanicznie rzędowa czwórka (4 tuleje, wał 4 wykorbienia, 4 tłoki i korbowody), pali tylko cylinder 2 (z=0,056); średnica = skok = 4"
- wyniki prób:
  - wszystko ×2,76 (280 mm): cofki; wszystko ×1,5: też cofki → winne było skalowanie dolotu/wydechu
  - tylko układ korbowy (`scale_crank.py`): pali; ×2,76 nie zwalnia po zamknięciu przepustnicy (bezwładność rośnie s⁵, pompowanie s³, tarcie łożysk 0)
  - lekki wał (masa ×s zamiast ×s³): zwalnia jak oryginał, ale ×2,76 nie ma siły; większe porty/rury nic nie dają (tylko „wiadro” w akustyce) → najpewniej płomień nie zdąży w 280 mm
  - **×1,5 (152 mm), tylko korbowy, lekki wał (`build15.py`): kręcą się bardzo dobrze, oba warianty (z przepływem ×1,5 i bez)**
- plan: generator Rumuna jako 12 cylindrów w jednej linii na wspólnym wale: 1–6 rząd A (wykorbienia co 120°, kolejność 1-5-3-6-2-4), 7–12 rząd B przesunięty o 60° wału; dwa kolektory schodzą się w jeden wydech; dwa sterowniki po 6 cylindrów, przesunięte o 30° wałka; turbo pominąć (nie ma takiej części); cylinder ×1,5; wzorzec okablowania: `i4_flatplane_engine.json` (wszystkie 4 palą); potem obroty 350–750, nagrania przez Audacity z pętli zwrotnej Windowsa

## Następne
1. test exe: wentylatory (45c, pomocnik, AI), zbiornik i kocioł, dym przy odpaleniu, dymek kotła; kolory dymu, `Turbo=no`, `Wear=1`, ochrona doładowania, termostat oleju, zimny start
2. ST44 (dwusuw): `Strokes=2` z przepłukaniem, dmuchawa od wału + turbo, ew. chłodnica powietrza; potrzebne DTR ST44/M62 (dane silnika z głowy: Kołomna 14D40, V12 ok. 230×300 — niesprawdzone)
3. wiatrak chłodnicy: obroty już są (`heat.rpmwz`/`rpmwz2`, `WaterCoolingFanSpeed`, dźwięk `radiatorfan1:`/`radiatorfan2:`), animacji w .mmd brak; model ST43 nie ma wiatraków jako submodeli, ST44 chyba ma; do tego ciepłe powietrze z wiatraka: falowanie (refrakcja, nowy efekt w obu rendererach) i lekka para w zimie
4. dźwięk silnika w exe (strumieniowo, z obrotów, listwy i zapłonów modelu) — osobna gałąź, dopiero na „dawaj”
5. awarie z przyczyn (zatarcie, filtry, turbo, wtryskiwacze, woda w oleju, wybuch skrzyni korbowej, przewrócony Rumun)

## Zasady
- małe poprawki: pytać przed zmianą i przed commitem/pushem; poprawki zepsutej kompilacji od razu commit + push
- nie generować podglądów/obrazków bez prośby
