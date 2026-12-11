# Rumun (ST43 / 060DA): zrzutka do nowego czatu (2026-12-11 wieczór)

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

## Budowanie (ważne)
- zawsze `build-gl46`, nigdy `build`: `cmake -S . -B build-gl46 -DUSE_LTO=OFF -DWITH_TESTS=OFF`, potem `cmake --build build-gl46 --config Release --target eu07 --parallel` (z konsoli GitHub Desktop)
- `build-gl46/` nie jest w `.gitignore` (jest tylko `build/`), więc „Discard all changes” w GitHub Desktop zjada `CMakeCache.txt` i .obj z `build-gl46` — tak się stało 2026-12-11, trzeba było budować od zera. Zaproponowane dopisanie `build-gl46/` do `.gitignore`, bez odpowiedzi
- w tym czacie nie było powłoki na komputerze Jana (tylko kopiowanie plików); commity szły przez klon w chmurze i push, Jan robi pull w GitHub Desktop; przy pullu odrzucać tylko pliki z commita, nie wszystko

## Dane gry (lokalnie, nie SVN)
`G:\Maszyna2510\dynamic\pkp\st43_v1`, prawdziwe definicje to 5 plików, reszta to `include`:

| plik | czym się różni | dołączają go |
|---|---|---|
| `060da.fiz` | oświetlenie 144 V, bez SHP | `060da2.fiz` |
| `060da_278.fiz` | inny hamulec (MaxASBP 1.25, opóźnienia), L=17.4 | `060da_354_old.fiz`, `060da_403.fiz` |
| `060da-297.fiz` | SHP, oświetlenie 110 V | — |
| `st43-272.fiz` | bez SHP, inny rozstaw osi | — |
| `st43-r004.fiz` | SHP, oświetlenie 110 V | `060da-149.fiz`, `060da-2335.fiz` |

W linii `DieselModel:` wszystkich pięciu: testowe `LambdaLimit=1.3 TurboLag=5 Wear=0.5` — do usunięcia później. Do testu dymu w `eu07.ini` (profil): `gfx.smoke.exhaust yes`.

## 12LDA28 (od Jana)
- dwie rzędowe szóstki w jednym bloku, dwa wały, przestawione o 60° (wał do wału na przekładni głównej 1:1.44); 750 obr/min to obroty wałów (zgadza się z widmem sampli)
- jeden wydech, jedno turbo
- każdy rząd pali co 120°, razem równo co 60° (6 zapłonów na obrót); składowe co 3. rząd w nagraniach = rzędy brzmią inaczej (wydech, odległość mikrofonu), stąd charakterystyczne „pierdzenie”
- po podgrzaniu (40 °C wody, bez tego nie odpali) pali od pierwszego obrotu, więc wypadające zapłony na zimno u Rumuna mało sensowne; kręcenie bez zapłonów tylko przy pustym układzie paliwowym / odciętym paliwie — nie ma takiego nagrania
- stopień sprężania i fazy rozrządu: do oszacowania (Jan nie podał)

## Dźwięk z sampli (`dzwiek/`)
- sample w `G:\Maszyna2510\sounds` (listing urywa się na 2000 plikach, przed `697_…`; nazwy brać z .mmd albo od Jana)
- `697_st43-idle-1..4` (44 kHz, 3,5–7,7 s): naprawdę 352, 496, 592, 723 obr/min (etykieta „750” to 723); 350 bardzo powtarzalny (64 %), reszta mniej (zmienność spalania)
- `20786_st43-idle-1..6` (22 kHz, 2–3 s, inny mikrofon: −4..7 dB basu, +5..7 dB średnicy): ok. 434, 532, 584, 595, 611, 713; Jan: 2, 3, 4 brzmią spoko, 5 i 6 słabo; po wyrównaniu korektorem (`eqmatch.py`) różnica ~1 dB
- starty: `697_st43-start`, `24150_st43_start`, `4135_st43_start`, `4198_st43-333-start`, `20786_st43-idle-start`; podziału na rozrusznik / kręcenie / zapłon nie ustalono
- metoda (`synth.py`): cykl 720° dzielony na 12 kawałków po 60°, TD-PSOLA — kawałki grają w naturalnym tempie, przesuwane w czasie na zadane obroty, rezonanse zostają; kolejne prawdziwe cykle, nie średnia; sample mieszane równą mocą; test tożsamości 0,9999
- Jan: „synteza brzmi spoko”; problem: słychać przejścia między samplami (inny charakter pierdzenia w każdym nagraniu); zgranie cykli (`align.py`) daje niewiele, wąska strefa przejścia (±20 obr/min) pomaga; wariant z 3 samplami (352, 595, 723) w `variant3.py`; Jan nie ocenił jeszcze, który lepszy
- skrypty mają ścieżki z czatu (`/mnt/user-data/uploads/...`, `/home/claude/snd`) — do poprawienia przy użyciu

## Engine Simulator (`enginesim/`) — ODŁOŻONE (2026-12-11, decyzja Jana)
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
  - **×1,5 (152 mm), tylko korbowy, lekki wał (`build15.py`): „zapierdalają aż miło”, oba warianty (z przepływem ×1,5 i bez)**
- plan: generator Rumuna jako 12 cylindrów w jednej linii na wspólnym wale: 1–6 rząd A (wykorbienia co 120°, kolejność 1-5-3-6-2-4), 7–12 rząd B przesunięty o 60° wału; dwa kolektory schodzą się w jeden wydech; dwa sterowniki po 6 cylindrów, przesunięte o 30° wałka; turbo pominąć (nie ma takiej części); cylinder ×1,5; wzorzec okablowania: `i4_flatplane_engine.json` (wszystkie 4 palą); potem obroty 350–750, nagrania przez Audacity z pętli zwrotnej Windowsa

## Następne
1. test exe: nowe kolory dymu, `Turbo=no`, `Wear=1`
2. wiatrak chłodnicy: obroty już są (`heat.rpmwz`/`rpmwz2`, `WaterCoolingFanSpeed`, dźwięk `radiatorfan1:`/`radiatorfan2:`), animacji w .mmd brak; model ST43 nie ma wiatraków jako submodeli, ST44 chyba ma; do tego ciepłe powietrze z wiatraka: falowanie (refrakcja, nowy efekt w obu rendererach) i lekka para w zimie
3. dźwięk silnika w exe (strumieniowo, z obrotów, listwy i zapłonów modelu) — osobna gałąź, dopiero na „dawaj”
4. awarie z przyczyn (zatarcie, filtry, turbo, wtryskiwacze, woda w oleju, wybuch skrzyni korbowej, przewrócony Rumun)

## Zasady
- małe poprawki: pytać przed zmianą i przed commitem/pushem; poprawki zepsutej kompilacji od razu commit + push
- nie generować podglądów/obrazków bez prośby
