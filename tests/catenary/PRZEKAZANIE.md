# Sieć trakcyjna w exe MaSzyny: przekazanie (początek 2026-10-11, stan na 2026-12-06 21:15)

Ten plik jest dla Claude'a w nowym czacie. Jan robi modele 3D, Claude pisze kod. Zasada: wszystko jak w rzeczywistości, chyba że się nie da. Odpowiadać po polsku; gdy czegoś nie wiadomo, pytać Jana, nie zakładać.

## START TUTAJ – NAJPIERW: PRZEGLĄD CAŁOŚCI (od 2026-12-04 22:10)
- Główny przegląd projektu (co jest, czego nie ma, co będzie, jakie modele): dokument „Sieć trakcyjna MaSzyny – stan projektu”
  https://claude.ai/artifact/4wfYH2CuZLmvvHRGgtiNry, kopia w repo `tests/catenary/STAN.md`. Jan (22:06): koncepcje i notatki ciągle
  giną - każdy czat czyta go na początku, a po każdej zmianie (zrobione, nowa decyzja, nowy model, nowa koncepcja) aktualizuje dokument
  i odświeża STAN.md (eksport markdown) w tym samym commicie co kod.
- Jan 22:16: NAJPÓŹNIEJ przy każdym przekazaniu (zrzutce na nowy czat) dokument i STAN.md muszą być zaktualizowane - bez wyjątków.

## START TUTAJ – 2026-12-07 23:15 – PR #703 do stagingu kolegów, poprawki po recenzji (exe NIESPRAWDZONE)

- Cała `stabilna` poszła jednym commitem jako PR #703 (gałąź `siec-pr` na forku, bez tests/catenary, notatek i foreign_sources.txt). Poprawki do
  PR: zwykłe commity na `siec-pr`, PR odświeża się sam. Opisy i commity tam po angielsku. Nie wciągać `siec-pr` hurtem do gałęzi roboczych.
- Błąd znaleziony w recenzji (poprawiony tu, na `stabilna` i `siec-pr`): przy każdym podejściu kamery bryły przęsła dokładały nowe fragmenty do
  banku (pamięć rosła); teraz `solid_bank` trzyma fragmenty i wypełnia je na nowo (`fill_chunk`). Sceneria bez nowej sieci nie liczy
  przęseł co klatkę w `catenary_power_scene.cpp`. GeoTIFF: limit rozmiaru (tylko `stabilna` i `siec-pr`).
- Na `stabilna` i `siec-pr` niebo widmowe, wiatr z pogody i iskrzenie są domyślnie WYŁĄCZONE (eu07.ini: `gfx.atmosphere.spectral yes`,
  `weatherwind yes`, `catenary.arcing yes`). Na `siec-gl46` bez zmian.
- Paczka na SVN: pustych punktów w modelach NIE wycinać – exe czyta część z nich w grze (CatenaryFittings.point).

## START TUTAJ – 2026-12-06 19:15 – We na płaskowniku i nad ukośnikiem, linka V przy samej linie, uwagi Iet-107, numery słupów (exe NIESPRAWDZONE)
(Uwaga: godziny wpisów niżej z 6.12 po 19:00 są zawyżone - zegar tamtego czatu.)
- Wskaźnik We: płaskownik 20 x 2 mm (część solvera "sign_bar" bez modelu, bryła `sign_bar_solid` w stali przęsła) od ucha dolnego do
  górnego uchwytu, tablica na jego licu. Lewitował, bo modele we1-we4 mają 0,693 m, a liczone było 0,762 (wysokości w `kSigns`); tabliczki
  b / c mieszczą się teraz pod górnym członem, a gdzie nie - po staremu 4 cm obok. Mocowanie nad ukośnikiem, do odciągu (Jan: katalogowego
  w terenie prawie nie ma): `sign ... above`, w edytorze „Wskaźnik nad ukośnikiem”; rura odciągu - 4760-01, pręt 6007 - hak z płaskownika.
  Wchodzi: pod 508, nad 494 z 574 kart (185 na haku). Wydanie nie czyta `above`.
- Linka V przy „samej linie” (l61_siec_nowa_l13, s0153, karta 1204): przęsło-nosiciel leży 10 m niżej i punkt liny odpadał z kontroli
  odległości, więc uchwyty szły w osi X wysięgnika; od strony kotwy lina skręca 7 st. i było widać (`vee_rope_point`).
- Uwagi edytora: rozdział 7 Iet-107 dotyczy tylko V >= 160, a szedł do wszystkiego. Do 160: odsuw na łuku do 0,40 (karta 0008), z niego
  największe przęsło (R 673: 46,4 m, było 40,2 z suwaka 0,30); środek przęsła na łuku do 0,30 m do środka (Jan: 0,20 / 0,16 jest idealnie;
  od 160 dalej 0,10); różnica sąsiednich przęseł 10 % (4.6.1.2) tylko od 160. Suwak nowych słupów domyślnie dalej 0,30.
- Kotwienie środkowe: lina między uchwytami 5560/5570 przy słupie środkowym jedną parabolą (była z dwóch połówek, załamana przy wysięgniku).
- Zwory 0640 wg karty (Jan 19:17): sieci 3 / 4 / 26 / 30 jedna linka przy każdym słupie krzyżowym (lina - lina, „S” do obu przewodów
  łańcucha przelotowego; ten, który się tam zaczyna / kończy, ma tylko linę nośną), 32 / 35 / 36 / 37 tak samo po dwie linki. Sieć 20
  (YC120-2C150) jedna zwora na środku, 3 linki. Prawdziwa lk61 to prawdopodobnie YwsC120-2C (albo -M); łańcuchy w pliku są jako YC120-2C150.
- Numer słupa przy najechaniu / zaznaczeniu; na stronie Kotwienia numer zaznaczonego słupa i guzik „Kotwienie środkowe na tym słupie”.
- Suwaki kotwienia środkowego: od nowa tylko ono i dwa przęsła (`middle_device_changed`), wcześniej cały łańcuch ze wszystkimi wysięgnikami
  przy każdym ruchu; inne zmiany łańcucha z kotwieniem środkowym nie składają już wysięgników, gdy słup, lista i typ te same.
- Odciągi słupa do ziemi (z posadowieniem i fundamentem) przeniesione z „Regulacji” do „Słup i karta” (`render_catenary_ground_ui`); nowy
  staje wzdłuż toru (na końcu łańcucha za ostatnim słupem), drugi po przeciwnej stronie, guzik „Na drugą stronę” zamiast „Od drutów”; na
  nogach bramek też wzdłuż toru (Jan 19:39: bocznych odciągów nie ma). Strefa wiatrowa na stronie Druty.
- editor_pl.po: brak pustej linii przed czterema wpisami (m.in. „Wires”) - parser ich nie czytał; przy scalaniu .po pilnować pustych linii.
- Nowe typy sieci (20:15): z dokumentow YzC120-2C (DTR), CuCd70-2C, Fe70-2C, CuCd70-C, Fe70-C, C70-C, KB70-C, 2C95-2C (tabela CTK, trakcja.one.pl);
  na oko SKB70-2C, KB95-2C, YsKB95-2C, YsKB95-C, C150-C150, YC150-C150, 2C120-2C-2. KB = krzemobraz, s/S = skompensowana. Stalowa lina:
  `catenary_wire_metal: steel`. CR2 = sztywna siec (szynoprzewod) w tunelu Lodz Fabryczna, linia 17 km -0,142 do 2,250 - nie ma.
- Typy sieci wg PKP PLK (Jan 19:55, wykaz 2025/2026 stan 19.11.2026): `data/traction_lines.txt` (robi go `tests/catenary/plk_lines.py` z
  xlsx-a; opisy typow `type` recznie), `catenary::line_tables`. Na stronie Druty podpowiedz dla srodkowego slupa zaznaczonego lancucha (bez
  niego - ostatniego slupa): linia i km z kilometrazu edytora, typ toru N i P, guzik "Uzyj" (nic samo sie nie przestawia); pod tym lista
  odcinkow wg numeru linii; opisy w dymkach "Typ sieci". Bez kilometrazu tylko lista, bez pliku nic. Doszly na oko SKB95-2C i C120-C.
  CR2 / CR3HS / GSST nie ma.
- lk61 na G: przestawiona 2026-12-06: tor N (l4 l5 l7 l9 l11 l13 l14 l16) YwsC120-2C, tor P (l1 l2 l3) YwsC120-2C-M, razem z `network`
  kotwien; l1 s0021-s0025 ma 4 przesla 62,1-65,1 m (-M do 62). Stacyjne C95-C bez zmian.
- Kotwienia biora typ sieci z lancucha, ktory sie na nich konczy (`assemble_anchor`), takze przy zmianie typu w edytorze; `network` we wpisie
  kotwienia to tylko zapas. Karta bez danych dla sieci sama bierze odmiane.
- Krzemobraz (Jan 20:32): `catenary_wire_metal: bronze` w 7 sieciach KB, lina nosna osobna bryla (`catenary_solid::bronze`), kolory "bronze" w
  traction_materials.txt (nowy #E0B861, przejsciowy #9E6926). Linka Y, wieszaki i linie z daleka dalej jak miedz; CuCd jak miedz.
- Druga zwora 0640 na lk61 (Jan 21:10): slupy lancuchow sie mijaja, koniec czesci wspolnej liczy `chain_common_part`. lk61 `deko/perony.scm`
  (perony Kusiet, Koniecpola) mial zle sciezki i brak `origin 16000` - poprawione na G:.
- Siec sztywna (GSST, CR2, CR3HS): nie robimy (nie ma modeli), dane z artykulu w SIEC_SZTYWNA.md.
- Uszynienie na betonach: Jan - nie teraz. Dalej czekają: pół pętli linki podwiązania (screen).

## START TUTAJ – 2026-12-06 21:15 – koniec czatu, przejście na nowy
- Wszystko wypchnięte (siec-gl46 ade366c, wszystko-gl46 0be9492); editor_pl.po na G: aktualny (kopia .bak-2026-12-06f).
- NOWE ZLECENIE (niezrobione): wskaźnik We na wysięgniku (`place_sign` w catenary_cantilever.cpp - tablica między uchem 4210-02 na
  wysięgu pomocniczym a 4760-01 na ukośniku, 0,762 m) „lewituje”. Jan chce linkę proceduralną między dolnym a górnym mocowaniem
  wskaźnika i górne mocowanie: na nieprzechylnych z rurą u góry - ta sama obejma co ukośnika, na przechylnych - „coś wymyśl, może
  linką obwiąż”. Pytania wysłane (bez odpowiedzi): gdzie lewituje (karty), czy brak obejmy 4760 czy tablica nie sięga ucha, skąd dokąd
  linka, czego chwyta się tablica na przechylnych.
  DECYZJA JANA (2026-12-06 18:27): nie linka - wskaźniki nie mają z tyłu mocowań, więc między górnym a dolnym mocowaniem wskaźnika
  proceduralny płaskownik 20 x 2 mm (od ucha dolnej obejmy do ucha górnej), a tablica We dosunięta do jego czoła (lico tablicy
  przed płaskownikiem, zamiast dzisiejszych 4 cm od osi rur). Górne mocowanie: na nieprzechylnych ta sama obejma co ukośnika
  (4760-01), na przechylnych - do ustalenia (Jan: „może linką obwiąż”).
- Czekają odpowiedzi Jana: pół pętli linki podwiązania (screen, stan łańcucha), linka V na słupie zerowym od strony kotwy (który
  łańcuch, karta), mocowanie uszynienia na betonach (ESN-2141 / 2510 / 2635A?), odległość słupów od miejsca kotwy z karty.

## START TUTAJ – 2026-12-06 21:00 – suwak A wysięgnika na zwisie (exe NIESPRAWDZONE)
- Przeciąganie zwisu po dźwigarze (`catenary_drop_spot`): tor szukany od nowa przy przewodzie (bez zapamiętanego miejsca) - Jan:
  na półbramce A się nie zmieniało, a odsuw skakał na -1,5 m (zapamiętane miejsce przy innym torze - ZAŁOŻENIE przyczyny).
- Zaznaczona bramka / półbramka, „Na zwisach”: suwak „A wysięgnika na zwisie” (tool.clearance, 0,50–4,50) w „Słup i karta”; dotąd
  na stronach bramek suwak lica był ukryty i A brało się z ostatniego lica (Jan: 2,83 m, „nie ma takiego” bez możliwości zmiany).

## START TUTAJ – 2026-12-06 20:45 – sama lina: przęsło z pełnego opisu, kotwienia; w budowie bez łapek (exe NIESPRAWDZONE)
- Sama lina nośna: nosiciel z `span_body` (wieszaki, naciąg, rozstaw, odciągi jak w całej sieci; bez `parallel`, `rope2` w dół), bo
  z `carrier_body` lina nie trafiała w uchwyty, a wieszaków nie było (rozstaw 0).
- Kotwienie w budowie przy samej linie: urządzenie nie zwisa, w kierunku liny (`input.slack` wył.); dźwignia przy samej linie
  (`tensioner_input::messenger_only`) pochylona o 45° otworem liny w stronę drutów; pracujące - bez łańcucha przewodów jezdnych
  (izolator, wyrównywacz, uchwyty), końce przewodów policzone.
- W budowie i przy samej linie bez ramion (łapek) na odciągu pomocniczym - Jan: „wypierdolmy łapki”; uchwyt ramion zostaje.
  Naddatek linki: pętla na rurze obok 4210 i koniec pionowo w dół.
- OTWARTE: Jan widzi z linki tylko pół pętli (linka z kauszą i zwisający koniec niewidoczne) - w złożeniu są; czekam na screen.
  Linka V na wysięgniku zerowym: uchwyt od strony kotwy nie trafia (jakby przepisany z drugiej strony) - czekam na szczegóły.

## START TUTAJ – 2026-12-06 20:00 – stan rozbiórki „sama lina nośna” (exe NIESPRAWDZONE)
- Łańcuch / słup `dismantled messenger_only` (stan 5; „messenger” jest słowem kluczowym podwieszenia, stąd nazwa). Przęsło jak przy
  rozebranej sieci: nosiciel 10 m niżej, bez styku i prądu; lina nośna (z Y) i wieszaki z uchwytami jako bryła dołączona na swoim
  miejscu (`catenary_span_messenger_solid`, geometria przęsła bez przerw podniesiona o kCarrierDrop). ZAŁOŻENIE: kształt liny jak
  z przewodami. `dismantled_hangers off` łańcucha - bez wieszaków (zapis tylko przy stanie 5).
- Wysięgnik: jak w budowie (podwiązany); słup z `dismantled_steady off` - bez odciągu pomocniczego, ramion i linek (w panelu słupa
  „Odciągu pomocniczego jeszcze nie ma”).
- Kotwienie: domyślnie jak w budowie (bez ciężarów); nowy stan kotwienia `dismantled working` - z ciężarami jak w całej sieci
  (osobne naprężacze liny i przewodów - kotwienia rozdzielone). Do sprawdzenia w exe: czy kotwienie przewodów rysuje kawałek przewodu.
- Wydanie nie czyta `messenger_only`, `working` ani `dismantled_hangers` - pojawiają się tylko, gdy użyte.
- Przy okazji: `write_chain` z pustym `power` pisze „power  voltage” (nie czyta się) - edytor zawsze daje źródło, nie ruszane.

## START TUTAJ – 2026-12-06 19:10 – podwiązanie w budowie, uchwyt odgromnika na linie z suwakiem (exe NIESPRAWDZONE)
- 19:30 poprawka: linka kończy się obok 4210 (nie przez obejmę); pętla na ramionach liczona od `arms_head` (zero modelu ramion
  leży przy przewodzie - pętli i końca od ramion nie było). Ramiona po podniesieniu odciągu sterczą w górę - do pytania Jana.
- Sieć w budowie (`tie_steady`): linka podwiązania najmniej 0,20 m (`kTiedCord`, było 0,06 - kausza się nie mieściła); kausza tylko
  przy uchwycie liny, więc wymaga miejsca na jedną. Naddatek wg Jana: z kauszy do rury odciągu pomocniczego, pętla 6 cm obok 4210
  od strony słupa (`kTiedWrapAside`), w dół do ramion (łapek), pętla na nich 0,12 m od punktu przewodu w stronę zawiasu
  (`kTiedArmsAt`, promień `kTiedArmsRadius`), koniec zwisa pionowo co najmniej 0,35 m (`kTiedTail`). Wszystko na oko.
- Odgromnik: `arrester_lead_at <m>` (podwieszenie, za "arrester") - uchwyt linki na linie nośnej tyle od słupa w planie, ujemne -
  w przęśle po drugiej stronie słupa (także przęsło kotwiczne); zapis tylko ≠ 1. Suwak w panelu odgromnika (−5…5, |x| ≥ 0,3).

## START TUTAJ – 2026-12-06 18:30 – słupy krzyżowe wg roli, linki w budowie, uszynienie przez przęsło naprężenia, temperatura (exe NIESPRAWDZONE)
- Przęsło naprężenia z szablonu (Jan: karta 0062, „słupy zerowe jakby zamienione”): na słupie krzyżowym przewód idący dalej do swojego
  kotwienia (lift) od strony słupa (kotwienia tam stoją), pracujący od strony toru - wcześniej sieć A zawsze od słupa, więc na K1
  było na odwrót. Na słupie środkowym z obiema pracującymi (13-0062-35) po staremu. „Zamień sieci” odwraca całość (tooltip nowy).
- Sieć w budowie: przęsło-nosiciel bez drutów (wszystko w przerwie) wychodziło z brył przed bryłami dołączonymi (`wires.empty()`
  w catenary_span_solid) - linki wysięgników z kauszami nie rysowały się wcale. Uchwyty przewodów wprost na rurze (120x „z”,
  contact_clamp*) i steady_end obracają się z rurą odciągu (`turn_steady`).
- Uszynienie: graf słupów łączy krańcowe przęsła łańcucha z przęsłem innego łańcucha pliku, przy którym biegną (przęsło naprężenia;
  czterosłupowe nie mają wspólnego słupa) - `earthing_graph_overlaps`; klucz grafu liczy też stojące przęsła.
- Temperatura: wysięgniki łańcucha obracane po jednym na kawałek (krok 4), potem przęsła jak dotąd.
- OTWARTE: uszynienie grupowe na betonach 1701/1711 - słupy nie mają `earthing` / `earthing_arm`; na G: są ESN-2141-12..20,
  ESN-2510-12..18, ESN-2635A, 6130-04/05 - pytanie do Jana, co z tego idzie na beton i z jakimi punktami. Zwis półbramki po
  dźwigarze - pytanie o komunikat na pasku. Kotwy do istniejących słupów - przyciąganie do 6 m; pytanie, jak daleko stoją.
  Śnieg bez rzeźby - bez zmian.

## START TUTAJ – 2026-12-06 17:00 – zwiernik od liny, kausze płasko, półbramka, „usuń cały łańcuch” (exe NIESPRAWDZONE)
- Zwiernik: na bocznej ścianie słupa PRZECIWNEJ do tej, z której przychodzi lina uszynienia (Jan: uszynienie z lewej - zwiernik
  z prawej, przód do toru); końcówka 6160-07 normalną od ściany, 6830 na tylnym rogu po stronie zwiernika; linka zwiernika z ostatniego
  punktu liny (`tails[standing].back().back()`).
- Kausze (chomątówki) odciągów drutu przy izolatorze obrócone o 90° wokół osi linki - leżą płasko (`thimble_at(..., Flat)`).
- Półbramka: zaznaczona ma suwak „Lico od osi toru” (przesuwa całą półbramkę w poprzek toru, jak przy bramkach,
  `catenary_mast_face` / `catenary_gantry_shift`); zmiana wysokości półbramki przesuwa w pionie zwisy wiszące na dźwigarze
  (podniesienie interpolowane wzdłuż dźwigara, w tej samej grupie undo).
- Przęsło czteroslupowe: kotwa jednej sieci może stanąć na słupie drugiej sieci (wcześniej wykluczone słupy obu sieci - kotwy nie
  kleiły się do istniejących słupów). OTWARTE: „słupy zerowe wstawiają się jakby zamienione miejscami” - czekam na kartę / screen.
- Panel łańcucha: przycisk „Usuń cały łańcuch” - kotwienia końców i przewodu, słupy łańcucha (te, których nie ma żaden inny
  łańcuch), sam łańcuch; jeden krok Ctrl+Z.
- OTWARTE dalej: przeciąganie zwisów wzdłuż dźwigara; sieć w budowie bez linek z chomątami i uchwyty Z na rurze w powietrzu;
  uszynienie przy przęśle naprężenia; uszynienie grupowe na betonach; śnieg bez rzeźby; temperatura przycina.

## START TUTAJ – 2026-12-06 15:00 – po przeglądzie Jana (24 punkty): poprawki i pytania (exe NIESPRAWDZONE)
- Przyłącze 13-0885: dwie krzywe Béziera - z tulei zacisku i do tulei końcówki płasko wzdłuż ich osi (30% odległości), garb pośrodku
  na wysokości `above` ze styczną poziomą (wg screena Jana). Ujemny suwak (jumper_along + jumper_shift < 0) przekłada zacisk do przęsła
  po drugiej stronie słupa (np. żeby linka minęła odgromnik).
- Zwora rozjazdowa i łącznik 0640: zwis linki między linami najwyżej połowa odległości zacisków (bliskie liny - krótkie „S”, nie pętla
  w dół do przewodu).
- Sieć w budowie (`construct`): zastrzał 6506 (role link / link_clamp / link_cord_clamp) zdejmowany.
- Edytor: Delete usuwa zaznaczoną bramkę / półbramkę (jak przycisk).
- 1901 jako słup: depth 0,38, width 0,58 (po `turn 90` w poprzek toru jest X modelu 0,38) - wysięgnik był 10 cm od lica.
- Minimapa (na `wszystko-gl46`, editormodeminimap.cpp): zawsze północ u góry (bez podkładu była na dole - w scenerii x rośnie na zachód,
  z na północ).
- Ustawienia ortofoto są w oknie Warstwy (Mapa > Ustawienia ortofoto otwiera je tam) - osobnego okna `###orthophoto` już nie ma.
- OTWARTE (pytania do Jana): zwiernik „z boku słupa” i 6830 znów obrócone o 90° (w którą stronę?); półbramka - odsuw od toru po
  wstawieniu, przesuwanie zwisów, zwisy za bramką w pionie; sieć w budowie bez linek z chomątami; uchwyty przewodów na rurze (Z)
  w powietrzu; kausze (chomątówki) odciągów drutu przy izolatorze o 90° na płasko; uszynienie wzdłuż szlaku znika przy przęśle
  naprężenia; uszynienie grupowe na betonach się nie stawia; śnieg bez rzeźby; temperatura dalej przycina.

## START TUTAJ – 2026-12-06 14:00 – zwory przęseł naprężenia, linki z luzem, proste wyjścia z zacisków, 6830 na rogu (exe NIESPRAWDZONE)
- Łącznik 0640 i połączenia 0642 / 0648: każda linka bierze przekrój łańcuchów w SWOIM miejscu (kolejne linki przesunięte o 0,3 m
  brały wysokość z przekroju pierwszej - przy słupie lina opada, zaciski mijały linę). Linka między linami dwóch łańcuchów wisi
  z luzem w dół (Jan: w terenie luźne, żeby nie zrywały się od temperatury, szczególnie rozjazdowe): `kRopeArcLift` -0,35 (0640),
  `kSwitchArcLift` -0,50 (0642 / 0648) - na oko; łącznik 9861-1 (0642) w najniższym miejscu zwisu. Linka zawracająca wychodzi
  z tulei na stałe `kTurnHandle` (wcześniej do 0,5 m - wielkie pętle), łuk w górę maleje o tyle, o ile linka schodzi.
- Linki sztywne: z końcówek 6160 / 6161 (przyłącze 13-0885 na wierzchu słupa, zwiernik) i z tulei zacisków na linach (5630 przyłącza,
  uchwyt odgromnika) najpierw prosto `kCordStraight` 0,03 m (Jan 14:07: 0,15 dużo za dużo, robiły się pętle), potem łuk; przyłącze
  13-0885: ramiona Béziera wzdłuż osi tulei 30% odległości, w górę 30% wzniosu (szło od razu ok. 60 stopni w górę). Lina uszynienia z uchwytów 6120 / 6130 - bez zmian (Jan 13:56:
  chodziło o końcówki, nie o uchwyty; `earthing_rope_points` umie prosty odcinek wzdłuż osi, wołana bez osi). Przyłącze 13-0885 i linka
  odgromnika siadają na łamanej liny tak, jak ją rysuje przęsło (`rope_point_at`).
- 6830 przy zwierniku: zero modelu na rogu tylnej ściany (model obejmuje róg; strona - od liny), przewód w punkcie "wire".
- Uszynienie indywidualne - ODŁOŻONE (Jan 13:44: nie teraz, modele). Ustalone: opcja słupa, wyklucza sekcję uszynienia grupowego;
  najpierw stalowe (karty 0861-0868, KATALOG 2 s. 102-109: 5670-1 przy fundamencie, pręt 5840 / kabel 5860 pod ziemią, 5680 na
  stopce szyny; wyk. 1 bliższy tok, 2 dalszy; 0862/64/66/68 podwójne; 0865-0868 pod S60), potem betony ESN-637 (AFL-70 po słupie,
  ESN-2651 na śrubach mocowań, ESN-2650 co 2,40 m, ESN-2652/2-3 na 1,75 m, pręt φ10 do ESN-2084-N; wykonania a-i: h odgromnik,
  i odłącznik) - wymaga punktów `earth` w modelach mocowań.

## START TUTAJ – 2026-12-06 13:30 – odgromnik na przęśle, zwiernik z tyłu, normalne brył, 161x top, bieżnia 50% (exe NIESPRAWDZONE)
- Odgromnik 7310: uchwyt równoległy (wg przekroju liny, `arrester_clamp_part`) i linka 9812-6 rysuje przęsło (`arrester_leads` w
  `span_extras`): punkt liny nośnej `middle_span_at` 1 m od słupa w planie (`kArresterClamp`), kierunek z punktu 0,2 m dalej, model przez
  `connector_clamps` (zero modelu z `clamp_shape_of`), linka z otworu wire_2 w stronę słupa i `stiff_cable` do przyłącza. Przęsło za
  słupem, ostatni słup łańcucha - przęsło przed nim. W `assemble` zostaje tylko przyłącze (`arrester_lead`, `arrester_clamp`).
  Usunięte `parallel_clamp` / `parallel_hole_lift` (nieużywane). Rola "arrester" w `swing_fixed` (odgromnik obracał się od temperatury
  razem z wysięgnikiem, a z nim punkty linki do uszynienia).
- Linka odgromnika do uszynienia: zacisk `kJumperClamp` (5630-08 - ZAŁOŻENIE jak 13-0885; karty 0681 / 0683 / 0684 - KATALOG 2 s. 25-27 - tej linki nie pokazują: jest tylko linka 9812-6
  do liny nośnej przez uchwyt równoległy 5560-5 / 5500-6 / 5570-6 / 5550-5, odgromnik uziemia belka na słupie; grupa 0800 też nie)
  na linie ze zwisem jak `earthing_rope_piece`, `arrester_earth_at <m>` (wpis podwieszenia, domyślnie 0,30, zakres 0,1-5; suwak 0,1-3
  „Arrester earth clamp from the pole (m)” + tłumaczenie).
- Jan 13:37: linki odgromnika do uszynienia na stalowych słupach nie ma (karty); zostaje jako OPCJA na słupach ze słowem
  `arrester_earth` w traction_supports.txt (betony 1701/1711): podwieszenie `arrester_earth_at <m>` = linka włączona (bez wpisu - brak),
  w edytorze checkbox „Arrester lead to the earthing rope” + suwak. Dalej: uszynienie indywidualne (karty 0861-0868, stare 0821-0826,
  ESN 637 / 641) - Jan: kabel przez wszystkie mocowania stalowe od góry do ziemi; wymaga dodania pivotów w części modeli.
- Zwiernik (`earthing_limiter`): na tylnej ścianie słupa (Jan: po przeciwnej stronie niż tor), przewód do niego z ostatniego punktu
  prowadzenia liny w 5180 (`Earthing.tails[standing].back().back()`; wcześniej z końca łańcucha części), 6830 obrócone o 90° w lewo
  patrząc z góry (X modelu wzdłuż ściany, -Y od słupa). Pod ziemią przewód idzie dalej do szyny.
- `add_box`: trójka osi prawoskrętna - ściany CCW z zewnątrz jak rury (Jan: bryły zastępcze miały odbite normalne).
- `kOverlapAlong` 0,7 -> 0,5 (Jan: przęsła naprężenia na lk61 zachodzą na ok. 63%); tooltip i tłumaczenie poprawione.
- traction_supports.txt: `top` 161x = wysokość modeli (1611 8,218, 1613 7,818, 1614 7,418; Jan: uszynienie wbijało się w wierzch).
- Dane na G: (nie w repo): lk61 - usunięte ok. 2230 dubli w deko (kopie .bak-20261206), słupy WN w tory/cze.scm z teksturą w p6,
  slupy_wn.scm z istniejącymi teksturami, slup_b2_przel_lp.inc z poprawnym `/*`. Model 7310-01.t3d ma `Map: siec_trakcyjna\siec`
  (różowy) - Jan poprawi w Blenderze.
- Testy: ts, tsc, te - wszystko OK (te: LPN wychylny miał zaszyte 8,4 = 0,2 + stary top 1611-11; poprawione na 8,418).

## START TUTAJ – NOWY CZAT 2026-12-06 01:20 (zrzutka) – po nocy z Janem (exe NIESPRAWDZONE)
- Commity: 8428c97, a016abb, 13b6273 (siec-gl46, zmergowane do wszystko-gl46, wypchnięte). Dane i shadery wgrane na G: (md5 ok).
- Śnieg: z powrotem rzeźba z pochodnych ekranowych (Jan: nowa w świecie wyglądała na niską rozdzielczość); zostały: ilość z `f_normal`
  (nie z normal mapy - znikał z bliska), szyna zwisów z nóg bramki (`drop_rail`).
- traction_supports.txt: `skin` słupa MUSI stać zaraz po `model` - za `arrester <nazwa>` parser bierze go jako teksturę odgromnika
  (tak zgubiła się tekstura odgromnika). 1901-0X: bramki_new1 + `turn 90` (KIERUNEK OBROTU do sprawdzenia przez Jana), 166x:
  etg_dwuteo_pal. Edytor: lista tekstur słupa + warianty jego tekstury domyślnej (1901 -> wszystkie bramki_*).
- y_length "0 7" we wszystkich sieciach z Y (Jan: Y także na przęsłach krótszych niż katalogowe). lk61: przęsła 39 m, kotwienia
  czterosłupowe -> YwsC120-2C (13-0060-26). YC120-2C150 ma w kartach tylko sześciosłupowe 23-0060-20 (na prostej).
- `catenary::chain::too_short()`: łańcuch z jednym podwieszeniem i kotwieniem jest poprawny (czterosłupowe przęsło naprężenia: sieć B =
  kotwienie + słup krzyżowy); automat `catenary_overlap_place` zakłada wtedy łańcuch i kotwienie.
- NIEROZWIĄZANE: panel „Przęsła naprężenia” nie wykrywa przęsła (także na starym, zapisanym końcu lk61). Czekam od Jana na linijkę
  „najbliższy: … w poprzek / wysokość / obok siebie” spod „brak”. Kryteria w `catenary_chain_overlaps` / `overlap_measure`.
- NIEROZWIĄZANE: odsuw 0,30 -> 0,31 na łuku z przechyłką (uwaga ma zapas 1,5 cm; przyczyna nieznana, podejrzenie: oś toru szukana od
  nowa po drutach `catenary_spot_of`, wysokość do `catenary_cant_shift`).
- Edytor: „Przelicz łańcuch” (`catenary_chain_refresh`), „Przelicz całą sieć” (`catenary_scene_refresh`, też `link_overlaps`);
  scalanie odcinków uszynień / LPN / przewodów wzmacniających („Scal z nim”, `earthing_join`); zastrzał 6506 domyślnie na nowych
  rurowych (`tool.brace`, checkbox „Zastrzał 6506”).
- 5520-06/07/08: Jan przerobił na `y_start` / `y_end` jak 5520-16..18 (dawne wire_2_* dalej czytane po staremu).
- Do zrobienia modele (Jan, pod odłączniki i zwierniki): 6810, 6820, 6840, 6850, 6860, 6870, 6531, 6515, 6421, 6361, 6351, 6342, 5710,
  4960, 4970, 4830, 4820, 4811, 4790, 4780, 4770, 4750, 7801?, 7380, 7370, 7360, 7350, 1499, 1540-1590, mocowania na słupy strunobetonowe.
  Modeli bez miejsca (6306, 5320, 5350, 5360, 5450, 5500-05/07, 5550-06) nie używać (Jan: „jak nie masz, to nigdzie”).
- Ułożenie 6830 w zwierniku: Z w pionie, X jak X słupa (Jan) - zrobione tak.

## START TUTAJ – NOWY CZAT 2026-12-06 00:00 (zrzutka) – 0463, zwiernik, śnieg, uwagi edytora, temperatura po kawałku (exe NIESPRAWDZONE)
- Gałęzie: praca na `siec-gl46`, zmergowane do `wszystko-gl46`, obie wypchnięte. Commity tej tury: dd282a4, 3269a62.
- 4590-01 czyta ucha `eye_1` / `eye_2` (Jan przemianował), 4590-02 `eye`, 4590-03 bez ucha. Uchwyt 4590 bierze teksturę bramki:
  `drop_beam_skin` (dawny wpis z teksturą bramki w `skin`, potem bramka zwisu, inaczej "none").
- 43-0463 kotwienie stałe na zwisie: kotwienie `on <zwis>` z urządzeniem stałym (0403...) -> `tensioner_input::beam`: bez uchwytów
  słupa, w zerze 4590-02 (`bracket_beam`, Y modelu w stronę drutów), oba łańcuchy z ucha na szaklach 4720 zamiast 4430; ucho z modelu
  (`beam_reach`), domyślnie 0,385. Wpis urządzenia "beam <uchwyt> <ucho> <szakla> <długość>" opcjonalny. Rozkradzione - 4590-03.
- V kotwienia środkowego: `catenary::vee_center` (solver) przesuwa środek tak, żeby 2 x 5570 i 6410 były >= 0,25 m od wieszaków;
  luz liny przy słupie środkowym `kMiddleLoop` 0,10 m.
- Zwiernik (karty 23-0891 / 0892): `holder <słup> limiter near|far` na słupie końca sekcji z kotwieniem (`earthing_limiter`): bryły
  zwiernika 7360, wspornika 6810 i 6621 (modeli BRAK), 6830-01 co 1 m po czole słupa (ułożenie modelu - ZAŁOŻENIE: Z w pionie, X od
  słupa, punkt "wire" na przewodzie), 6160-07 przy zwierniku, 6161-07 przy szyjce szyny; oś toru `track_axis_at` (średnia zygzaka).
  0893 (do środka dławika) i 0895 - nie ma. W edytorze: lista przy uchwycie.
- Przyłącze 13-0885: `jumper_shift <m>` (±1 m wzdłuż liny, suwak w edytorze); słupy 161x - końcówka 6161-08 na wierzchu w osi słupa.
- Linki połączeń (`connector_cable`): przy zawracaniu wyjście z tulei min. 0,22 m, losowość stała dla miejsca (`cord_random`),
  ramiona V też.
- Śnieg (shadery ogl46 + vk14, wgrane na G:): `snow_bump` - relief różnicami w świecie (bez dFdx wysokości), SNOW_DEPTH 0,02, zaspy
  2,5/m, odcień cieńszych miejsc; ilość i cienkie przekroje z `f_normal`, nie z normal mapy (znikał z bliska). Zwisy: szyna z nóg
  bramki (`drop_rail` w `rail_near`), kotwienie na zwisie też.
- Edytor: `kStaggerSlack` 1,5 cm na odsuw i środek przęsła na łuku; promień przęsła z toru (`span_track_radius`), `at_switch` - bez
  uwag przy rozjazdach. Przyczyna 0,30 -> 0,31 NIEZNALEZIONA (podejrzenie: oś toru szukana od nowa po drutach albo przechyłka) -
  zapytać Jana, czy też na prostej.
- Temperatura: `temperature_chain_step` - łańcuch po kawałku (kotwienia + wysięgniki, przęsła po jednym `make_span` w miejscu,
  `assemble_middle`, `span_extras` po jednym). Jan: w edytorze na l61 dalej przycina - sprawdzić po nowym exe; jeśli dalej, mierzyć
  (`temperature_turn` całego łańcucha i kotwienia w jednym kroku).
- 5440: ucho czytane z modelu (Jan przesunął je pod linę, przy krawędzi) - bez zmian w kodzie.
- Pytania do Jana (otwarte): gdzie idą 6306 (01/04/06/09), 5320, 5350, 5360, 5450 (karta 0576), 5500-05/07, 5550-06; ułożenie 6830.

## START TUTAJ – 2026-12-05 22:10 – 0416 z modeli 4590 / 4720 / 7150 (exe NIESPRAWDZONE)
- Modele Jana: 4590-01 (dwa ucha "eye" ±0,385 m - ta sama nazwa obu, czytane jedno, drugie lustrzane), 4590-02 (jedno ucho), 4590-03
  (bez ucha) - jedno wykonanie (Jan: dźwigary w jednym wymiarze); zero w spodzie dźwigara, model 0,85 x 0,98 m (obejmuje dźwigar).
- 63-0416 (`beam_anchor_side`): 4590-01 w zerze zwisu, Y modelu wzdłuż toru; z każdego ucha szakla 4720-01 i izolator 7150-01 wzdłuż
  liny (`middle_part_along`), lina od końca izolatora. Bez modelu 4590 - bryły jak dotąd.
- Do zrobienia: 0463 (kotwienie stałe do dźwigara - 4590-02, jedna strona), 4590-03 na rozkradzionej sieci.
- 6830-01/-02 (Jan: "mocowanie kabli do słupów"): z tabel kart 18-0891..0895 (tom 2 s. 113-117) - uszynienia indywidualne słupów:
  6830-1 / -2 po 7 szt. (uchwyty kabla na słupie, -2 w wykonaniach 5/6), z 6810/6820, 6850-1, 7360-1, 6160-7/6161-7, 6621-1.
  Uszynienia indywidualnego (kabel po słupie do szyny) jeszcze nie ma - osobna robota.

## START TUTAJ – 2026-12-05 22:00 – 13-0885 i 5640 z modeli, starsze zaciski Y (exe NIESPRAWDZONE)
- Przyłącze 13-0885 (`earthing_rope` -> jumper): zacisk 5630-8 na linie (linka przez jego tuleję wzdłuż liny, wychodzi w stronę słupa),
  końcówka 6160-8 na wierzchu słupa (płasko, Y modelu od słupa do zacisku, linka w tuleję wire_start -> wire_end poziomo); modele idą
  przez connector_clamp_models przęsła (earthclamps). Słup bez uchwytu (bare, końcówka na ścianie) - bez 6160. Bez modeli jak dotąd.
- Odciąg pośredni (ktoś ma pull_from na niego): na linie nośnej 5640-01 (zero w osi liny, otwór "wire_1" 3,5 cm nad nią) zamiast
  owinięcia; lina dalszego odciągu startuje z otworu (pull_start + 3,5 cm) bez kauszy. Dodanie / usunięcie dalszego składa od nowa
  tamten.
- Linka Y: sieć czarna / zaśniedziała - dawne 5520-06/07/08 (karty 0587/0588), linka wg wire_2, wychodzi niższym końcem do podwieszenia.

## START TUTAJ – 2026-12-05 21:45 – hałda modeli Jana z 21:19, odgromnik wg przekroju liny (exe NIESPRAWDZONE)
- Uchwyt równoległy linki odgromnika wg karty 93-0681 (przekrój liny nośnej): L70 5560-5, L95 5500-6, L120 5570-6, L150 5550-5 - modele
  5560-01, 5500-06, 5570-02, 5550-05 (`arrester_clamp_part`); linka w drugim otworze z modelu (`parallel_hole_lift`: 5550 nad liną,
  reszta pod). Bez typu albo modelu - jak dotąd (4 i 10 - 5560, inne 5570).
- Nowe modele (G:, 21:19), jeszcze NIEUŻYTE, z kart (OCR tabel + stopki): 5350-1 - 43-0567 (dodatkowy przewód jezdny, niezrobiony);
  5450-1 - 23-0576 (wieszak, typy 0570-0579 niezrobione); 5520-7 / -8 - 23-0587 / 0588 (linka Y, teraz KUCA 5520-16/17/18 - którą
  wersję, do Jana); 6160-8 + 5630-8 - przyłącze 13-0885 (dziś sama linka); 6160-7 / 6161-7 / 6621-1 - uszynienia 18-0891..0895;
  5640-1 - odciągi pośrednie 0315/0316/0325/0326 (zamiast końcówki 6303-7); 6306-1/4/6/9 - końcówki linek (6306-9 na L185 w 23-0621);
  5320-01, 5360-01 - bez kart w OCR. Punkty: 5320 wire_1/wire_2 ±4 cm (Y), 5350 a/b ±4 / ±6 cm, 5360 wire_2/3 ±1,9 cm, 5450 eye,
  5640 wire_1 3,5 cm nad, 6160/6161/6306 wire_start/wire_end wzdłuż Y modelu.

## START TUTAJ – 2026-12-05 21:30 – modele 5400 / 5590 / 5630 w połączeniu przewodu wzmacniającego i kotwieniu (exe NIESPRAWDZONE)
- Nowe modele Jana na G: 5400-05/06/07, 5590-01/02, 5630-03/05/08, 5550-05/06. Punkty: "wire_1_start" - "wire_1_end" przewód przez
  zacisk, "wire_2_start" - "wire_2_end" tuleja linki. 5400: zero w wire_1_start, tuleja 3,89 cm nad przewodem; 5590: zero w śrubie,
  lina 3,05 cm pod nim, tuleja 2,8 cm pod liną; 5630: zero w wire_1_start, tuleja 1,56 / 1,85 cm nad przewodem; 5550: jak 5570, druga
  lina 3 cm nad. Surowe liczby w pliku t3d są w układzie Blendera, CatenaryFittings.point daje układ silnika (x = -X, y = Z, z = Y).
- `clamp_shape_of` / `clamp_lift`: zacisk połączenia ustawiony tak, że środek przewodu w zacisku jest w osi przewodu, linka przez środek
  tulei (wysokość i długość tulei z modelu); tuleja po złej stronie (5630 na AFL - linka z dołu) - model obrócony o 180° wokół przewodu.
  6601 / 6605 bez zmian (punkt "wire_1", stałe).
- Kotwienie przewodu wzmacniającego 23-0419: końcówka 5630-05 (AFL 70-120) / -08 (150/185) z modelu na końcu łuku (`feeder_lug_place`,
  część kotwienia w układzie słupa), bryła zastępcza tylko bez modelu.
- 5550 (uchwyt równoległy) jeszcze nigdzie nie użyty - gdzie ma iść, do ustalenia z kartą.

## START TUTAJ – 2026-12-05 21:00 – zmiana temperatury bez zamrożenia (exe NIESPRAWDZONE)
- Jan: zmiana temperatury zamrażała grę na 2-3 s (jedna stacja Turów). Pomiar na jego `l61_siec_nowa.scm` w testach: 700 ms, z czego
  660 ms to przeskładanie 39 wysięgników łańcuchów z kotwieniem środkowym (skrypt składania parsowany od nowa, ~3500 modeli od nowa).
- `turn_suspension`: wysięgnik obracany na miejscu - przy składaniu zapamiętane części obracane z zawiasem (`turn_parts`: model +
  położenie w układzie wysięgnika), oś, promień, oś toru; przy zmianie temperatury nowy kąt jak w assemble, części `catenary_part_place`,
  linki proceduralne (steel / copper / cord_lines), przyłącza odgromnika, wire_pair, net_b, siodło obrócone `turn_frame`, swing_wire /
  swing_rope od nowa. Odciąg wielotorowy idący dalej (pull_from) - składany od nowa jak dotąd. Test: części jak przy wczytaniu od razu
  w -20 °C (do 1,3 mm, 0,04° - głowica 4170 i 5440 liczone z przęseł), żadnej rury wysięgnika od nowa. Wynik: 700 -> 43 ms.
- `catenary_scene_temperature_later` + `catenary_scene_frame( kamera )` (simulation.cpp co krok obok kołysania, editormode update):
  zmiana tylko zaznacza (porównanie temperatury jak dotąd), klatka przelicza najbliższe kamery łańcuchy / kotwienia, ok. 2 ms na klatkę
  (zawsze co najmniej jedno), dalej niż 2 km czeka (szukanie co 0,5 s). `catenary_scene_temperature()` nadal wszystko od razu (testy).
  Suwak temperatury w edytorze też przez kolejkę (wcześniej przeliczał wszystko co klatkę przeciągania).
- Składanie wysięgników: wyrażenia rozkładane raz (`expression_terms`, pamięć podręczna po napisie), `to_number` od razu odrzuca nazwy
  (litera / _) bez strumienia. Wczytanie stacji 1451 -> 823 ms. Pełna kompilacja skryptów (nazwy -> indeksy) niezrobiona - za duża
  przeróbka interpretera.
- Atrapa w testach: każdy model to osobny TAnimModel (`mock_index`), `catenary_part_delete` / `_place` zapisują się w State.created
  (alive, angles).
- Nadal od nowa przy zmianie temperatury: kotwienia (ciężary) i przęsła łańcuchów z kotwieniem środkowym (u Jana ~2000 modeli
  osprzętu przęseł) - teraz po kawałku, ale do przyspieszenia: przęsło mogłoby przesuwać swoje modele zamiast stawiać od nowa.
- C120-2Cg wyrzucona z notatek (Jan: o istnieniu wiedział chyba tylko Głowacki).

## START TUTAJ – 2026-12-05 16:45 – rozbiórka kotwień: przegub prosto, rolki poza słupem, wózek pionowo; mostek 23-0419 (exe NIESPRAWDZONE)
- Zrzuty Jana z 15:42 były z KOTWIENIA ŚRODKOWEGO (uchwyt 5560/5570, nie 5440) - to ten sam błąd co esowania, poprawiony w 31203ad
  (lina w otworze liny nośnej, dolny otwór pusty). 5440 przy wysięgniku bez zgłoszonego błędu.
- `anchor_hang`: pierwszy człon w uchwytach (4430 / 4450 / 5040, rola mount.1 albo <drut>.1) zostaje prosto, grupa zwisa z jego końca
  (`anchor_hinge_link`; tak samo `anchor_plumb_chain` w kotwieniu stałym). Kąt zwisu urządzenia z rolkami: jak najbliżej losowego
  80-85°, ale tarcze (promień dna rowka + 3 cm) 3 cm od ściany konstrukcji (`anchor_clear_angle`, co 1°). Rolki szeregowe (0471 / 0480):
  wózek (rolki ruchome, dźwignia, zabezpieczenie 4600, łańcuchy, końce drutów) wisi pionowo pod małą rolką stałą (`anchor_hang_carriage`).
  0471 w teście: kąt 75,6°, duża rolka stała 4 cm od ściany.
- Taśma Al 9915-1 proceduralnie (`add_tape`, 19:40): śruba 10 x 1 mm, 12 podziałów na zwój, wierzch + krawędzie, tylko 15 mm wystające
  z zacisku (przy wejściu przewodu od przęsła i przy wyjściu końca). ZAŁOŻENIE (Jan nie wie): jedna warstwa, zwój przy zwoju; gdy
  0,70 m nie starcza na zacisk + 2 x 15 mm (AFL150/185) - z odstępami (`tape_pitch`). AFL70 przy 5180: skok 10 mm, ok. 216 trójkątów.
  Ogonki taśmy na wietrze (stan 3-4, rozbiórka) - pomysł, niezrobione.
- Kotwienie przewodu wzmacniającego 23-0419 (kolprojekt1.pdf s. 157, plik ko1/p-156.jpg): taśma Al (teraz śruba, wyżej) na zawinięciu w 5180,
  koniec AFL łukiem R 0,12 m do słupa i w górę, końcówka 5630 bryłą 7 cm (`feeder_anchor_tail`) - do podmiany na model 5630.

## START TUTAJ – 2026-12-05 16:30 – esowania kotwienia środkowego, śnieg z rzeźbą (exe NIESPRAWDZONE)
- Kotwienie środkowe: `middle_clamp` zwraca końce otworu liny kotwienia (`wire_2_start/_end` 5560/5570, 3 cm pod liną nośną); ramiona V
  (esowania) przechodzą przez ten otwór i od końca bliżej 6410 schodzą łukiem; lina przy słupie środkowym też przez otwór (było: w osi
  liny nośnej - Jan: „górne mocowania esowań trafiają w to samo miejsce”). Punkty modeli z `CatenaryFittings.point` są w układzie silnika
  (t3d po InitialRotate: x = -X, y = Z, z = Y Blendera) - surowe liczby w pliku t3d są w układzie Blendera.
- 5440 linki V: ucho czytane całym punktem `eye` (`read_clamp_eye`, dowolny kierunek w poprzek liny) - dla obecnego modelu wynik ten sam
  co wcześniej (3,75 cm pod liną). Zgłoszenie Jana „linka i lina w tym samym mocowaniu” (zrzuty 15:42, sieć YC120-2C150, lk61_dev)
  NIE odtworzone w teście na jego `l61_siec_nowa.scm` (pary 5440 co 25 cm) - zapytany, które podwieszenie i czy długa biała to Y.
  Uwaga: exe Jana ma w nazwie d070437 (wersja z konfiguracji CMake), ale źródła są z 903900c (sprawdzone md5).
- Śnieg: wysoko (4-7,5 m nad szyną) i na cienkich przekrojach (krzywizna z fwidth we frag) mniej; specular gaszony; `snow_height`
  w dust.glsl (warstwa ~1,2 cm, grudy 7/m, ziarno 45/m do 12 m) i bump normalnej (surface gradient z dFdx/dFdy) we frag, normalna
  mapy przykryta śniegiem. Ustawienia: snow_top 0.80, snow_side 0.40, snow_gloss 0.97, snow_reflection 1.0.
- Kotwienie przewodu wzmacniającego (23-0419) jest; brak tylko mostka (taśma Al 9915 0,70 m + końcówka 5630-5/-8) - zapytany, czy robić.

## START TUTAJ – NOWY CZAT 2026-12-04 20:30 (zrzutka)
- Repo: Jano211/maszyna_, praca na `siec-gl46`, po każdym commicie merge do `wszystko-gl46` i push obu. Ostatni commit kodu: 6edf257.
  Testy: tests/catenary/build.sh (t, te, ts, tsc, tc, tk, tt; argument tests/catenary/data/), składnia GCC na prawdziwych plikach -
  INC z sekcji niżej / podsumowań. Modele Jana: G:\Maszyna2510\models\siec_trakcyjna\components (folder podłączony), dane gry:
  G:\Maszyna2510\data (traction_materials.txt - już podmieniony na nową miedź), lang: G:\Maszyna2510\lang.
- Ostatnie trzy commity (71f2626, 3a77c59, 6edf257) Jan NIE widział jeszcze w exe: zaślepki końców drutów / linek, 5420/5440 wzdłuż
  drutu, linka Y z kąta zacisku 5520 (bend_y), uchwyt odległościowy w połowie między wieszakami, jaśniejsza miedź, kausze 6301 +
  złączki 6311 + kutasiki na linkach wysięgników, odciągach i wieszakach. Najpierw zapytać o wrażenia z exe.
- Do zrobienia (kolejność wg Jana):
  1. [zrobione 21:00, niesprawdzone w exe] V w wysięgnikach - jedna linka przez kauszę przy 4210, końce z liny przęseł.
  2. [zrobione 21:00, niesprawdzone w exe] Stalowa lina 10 mm (9832-02) - kausza 6305 (model jest) + ściski 5290 (od 21:35 z modelu).
  3. [zrobione 22:30, niesprawdzone w exe] Połączenia prądowe: 6601 / 6605 z modeli; 9861-1 jeszcze nie ma.
  4. Przegląd katalogów, gdzie idzie drobnica (6301/6311/6303/6305/6306/5270/5640) - OCR: /home/claude/scripts/ocr2.py.
  5. Dawne: presety regulacji, łuki/opalanie pantografu, 4750, guy_N.
- Zasady Jana: mało małych commitów (przy drobnych poprawkach pytać przed zmianą i przed commitem), pytać zamiast zakładać, kolory hex,
  bez podglądów graficznych bez prośby.

## START TUTAJ – 2026-12-05 15:30 – przyłącza przewodu wzmacniającego (0621 / 0622) i drobnica uszynień (exe NIESPRAWDZONE)

- Jan 14:41: modele dla uszynień i przewodów wzmacniających, drobnica przyłączy, przyłącza przewodów wzmacniających do sieci
  („w starym Kolprojekcie cz. 1”). Stary Kolprojekt czyta się teraz z obrazów stron (`pdfimages -j` → /home/claude/ko1, stopki OCR
  w footers.txt) – karty 23-0621 / 23-0622 na s. 216 / 217, zespoły uszynień 0800 na s. 235–251.
- Kod: `connection … 0650` do sekcji przewodu wzmacniającego AFL bierze zaciski z 0621 / 0622 (`feeder_clamps`: 5400-06, 5590-01 / -02
  wg przekroju liny, 5630-05 / -08 wg AFL); bez modelu (punkt "wire_1") - bryła zastępcza (`clamp_model_exists`). Przewód rozdzielczy
  (L185) bez zmian (6601 / 6605). Test te „przewod wzmacniajacy z siecia (0621/0622)”.
- Lista modeli do zrobienia: MODELE.md I i J (wpisy „remanent 2026-12-05”), tabela w INWENTARYZACJA.md.

## START TUTAJ – 2026-12-05 16:00 – remanent względem katalogów (INWENTARYZACJA.md)

- Jan 13:26: „przeryć kolprojekty pod względem uproszczeń konstrukcyjnych względem katalogu” (wysięgniki, konstrukcje, uszynienia,
  wzmacniające, reszta). Wynik w `tests/catenary/INWENTARYZACJA.md`, narzędzia i wyniki w `tests/catenary/inwentaryzacja/`.
- Wysięgniki 07xx / 10xx–12xx (225 kart): rodzinami zgodne poza korkami 6531 (wszystkie), 4140-2 / 7010-2 jako -01, kilkoma kartami
  do weryfikacji na rysunku (6002 vs 6003, 4400, 1130, 6314, 4527, długości 6001 w 1064–1066). Decyzje Jana (np. 6205 w 104x) w generatorze.
- Karty bez śladu w kodzie: rozjazd krzyżowy 0081–0089, uszynienia indywidualne 0861–0868, połączenia szyn 0841–0851, tereny górnicze,
  głowice ze studzienką, fundamenty 14xx, słupy 1603/1607/1608, tablice 0009/0035/0041/0091/0092 (do przeczytania).
- Stary Kolprojekt 1973 (kolprojekt1.pdf) – OCR się wywalił na rasteryzacji (libpng) – do powtórki innym sposobem (pdfimages).
- Nic z remanentu nie jest jeszcze poprawione w danych – czeka na przegląd Jana (część to jego modele: korki, 4140-02, 7010-02).

## START TUTAJ – 2026-12-05 14:30 – poprawki po exe: 5440, kotwienie środkowe, 0640, sieć w budowie, śnieg, odciągi sieci (exe NIESPRAWDZONE)

- 5440 na linkach (V, ramiona 106x, izolator 7500): `vee_clamp( ..., Toward, ... )` obraca uchwyt wokół liny tak, że ucho (-Z modelu)
  wskazuje linkę (V i ramiona - ucho 4210 na dole, 7500 - środek pary uszu). Ucho 5440 sprawdzone w modelu: otwór wzdłuż X Blendera
  (w poprzek liny), r 9,8 mm, kausza w płaszczyźnie liny i linki - zgodnie.
- Kotwienie środkowe: PRZYCZYNA - `assemble_middle` liczył się w `rebuild_chain` PRZED zrobieniem przęseł (stare albo żadne), więc brał
  cięciwę / osobne rozwiązanie zamiast narysowanej liny. Teraz po `make_span`, w `refit_span_parts` (po InitTraction) i po przestawieniu
  podwieszenia. Uchwyty 5560 / 5570 i końce V z liny narysowanego przęsła (`middle_span_at` -> `catenary_span_point`), 6410 na przewodzie 1
  w przęśle przed, na przewodzie 2 w przęśle za (sieć jednoprzewodowa - ten jeden), kierunek z przewodu. Test te: 6410 8 cm od siebie.
  Położenia wzdłuż przęsła (1 m od środkowego, połowa ±1,5 m) były dobre już wcześniej (test z pozycjami modeli).
- 0640: test liczył zaciski na atrapach przęseł bez typu (lina w zerze, jeden przewód, rodzaj 10) - stąd 6605 = 4. Atrapa czyta teraz
  pPoint3/4 i (flaga `mock_span_types`) typ sieci: C120-2C przy dwóch słupach krzyżowych 6601 = 8, 6605 = 12, czyli 2 x (2 linki
  przewód - liny - przewód + lina - lina) - zgodnie z ustaleniem z 4.12 23:26.
- Sieć w budowie: (1) linki tylko liniami - przęsło-nosiciel (całe w przerwie) nie ma brył drutów, a `catenary_span_solid` i scenewalk
  uznawały bryły za wczytane tylko przy `solid.wires` - teraz każda bryła (linki, liny, AFL) wystarcza; przy okazji `drop_solid` zwalnia
  też `textured` (wyciek) i usunięty podwójny release; (2) obejma 4210 najdalej 10 cm od końca rury odciągu pomocniczego (`kTiedClampMargin`,
  ZAŁOŻENIE), dalej linka dłuższa niż minimum - test te na wszystkich 786 kartach z podwiązaniem: 0 za rurą; (3) linka podwiązania
  w płaszczyźnie wysięgnika (x z uchwytu liny); (4) przy uchwycie liny kausza (zagniecione na gotowo), przy 4210 bez kauszy - linka
  owinięta 1,5 zwoju wokół rury i dalej zwisa gołym końcem (rola `cord_slack`, bez kausz i złączek). ZAŁOŻENIA na oko: zwoje co 2 cm.
- Śnieg: kod był dobry, na G: leżały STARE shadery (dust.glsl, common.glsl, mat_normalmap_specgloss.frag z 15.11 - bez śniegu). Wgrane
  z repo do G:\Maszyna2510\shaders\ogl46 (CRLF, md5 sprawdzone po zapisie). ZASADA na przyszłość: zmiana w shaders/ogl46 = od razu
  kopia na G: (exe czyta shadery z folderu gry). vk14 nie ruszane (Jan na GL 4.6). gfx.catenary.snow yes w eu07.ini jest.
- Odciągi sieci 0311-0326 (karty 43-0311 ... 0326, 43-0361, 35-4270, 30-6303, Głowacki rys. 13.3): lina łamie się w 4270 (zostaje),
  ale 4270 stał zerem (osią liny) w punkcie zawieszenia ramion, więc ucho (32,8 mm pod liną, model Jana) wisiało pod ramionami; `armropes`
  ciągnął linę do ucha ramion i tam kładł kauszę "w nic". Teraz: ucho 4270 w punkcie zawieszenia ramion, oś liny 32,8 mm wyżej (`side`
  na linii słup-ramiona), jedna lina słup -> oś 4270, dalej do liny nośnej; w 4270 bez zakończenia (`passes_on` przy dowolnym załamaniu).
  Przy słupie kausza 6301-3 + 2 x 5270-3 (karta 0361; było 6311). Na linie nośnej lina owinięta wokół niej na podkładce karbowanej
  6303-7 (to NIE końcówka - karta 30-6303 to korytko pod linę; bez modelu) i spięta 2 x 5270-3 (było: 35 cm wzdłuż liny nośnej).
  Test te: 24 złożenia - ucho w ramionach, lina przez oś 4270; w łańcuchu 1 kausza, 4 x 5270-3, 0 x 6311.
- Generator etap0/gen_cantilevers.py był ZEPSUTY (kotwica EXTRA na starym wpisie 4490-00 "steel" - SystemExit przed zapisem, plik danych
  poprawiany ręcznie). Kotwica poprawiona; generator daje teraz plik identyczny z repo (poza CRLF - wynik zapisywać z LF).
- 4270 w danych: komentarz ZAŁOŻENIE zdjęty (oś liny wzdłuż Y, ucho 32,8 mm niżej - sprawdzone w modelu).

## (ZROBIONE 14:30, patrz wyżej) 2026-12-05 13:20 – ZGŁOSZENIA JANA PO EXE

- Odciągi sieciowe (karty 0311-0326): 4270 nie trafia w łapki, kausze nie trafiają w nic; "pojebane konstrukcje" - zbadać od
  zera, jak to jest składane (karty tom 3 / 5 vs kod odciągów), zanim cokolwiek poprawiać.
- Śnieg: shader pyłu/śniegu na słupach nie działa zimą ("jest zima i nic się nie zmieniło") - sprawdzić, skąd shader bierze
  porę roku / opad, czy ustawienie w eu07.ini włączone, czy działa pod GL 4.6.
- Sieć w budowie (state budowa / wysięgniki bez drutów):
  1. Linki tylko jako gl_lines, bez bryły proceduralnej - pewnie brak przęsła/drutów, więc brak materiału (bryły linek idą do
     przęsła w attach_span_solids). Trzeba nosiciela albo własnej bryły.
  2. Ucho 4210 potrafi wyjechać daleko poza rurę.
  3. Kausza + 6311 dobrze obrócone, ale nie w osi wysięgnika.
  4. Linka, która zwisa swobodnie w dół, ma być GOŁA - bez kauszy i złączki (Jan: zagnieciona byłaby już na docelowej pozycji).
     W rzeczywistości: przy uchwycie liny nośnej albo luźno uwiązana, albo zagnieciona z kauszą na gotowo; do 4210 idzie luźna
     linka, robi pętle / esy (może podwiązuje łapki drutu) i dopiero zwisa w dół bez żadnego zakończenia.

## (ZROBIONE 2026-12-05 14:30) 2026-12-04 23:25 – DO ZROBIENIA NAJPIERW (Jan, exe po dfb8f74)

- BŁĄD: 5440 linki V wysięgnika nie obraca się w stronę kauszy i linki - ucho zawsze pionowo w dół (`vee_clamp`: up = pion
  rzutowany na płaszczyznę prostopadłą do liny). Poprawka: obrót uchwytu wokół osi liny tak, żeby -Z modelu (ucho) wskazywało
  kierunek linki (od uchwytu do ucha 4210, rzut na płaszczyznę prostopadłą do liny); ucho (`Top + up * eye`) liczyć z tym samym
  "up". To samo dotyczy linek ramion 106x (`single_cord_path`) i podwieszenia izolatora 7500 (`section_hanger_pair`) - tam
  kierunek do środka pary uszu. Sprawdzić też, czy kausza w tym uchu siedzi dobrze po obrocie.
- 0640 po 23:26: osobne linki przewód k - liny - przewód k (każdy przewód) + lina - lina; łuk między linami niżej (kRopeArcLift 0,12), też na rozjazdach. Test 0640 nadal liczy 6605 = 4 - sprawdzić, czy liczy jeden łącznik.
- BŁĘDY kotwienia środkowego (Jan 23:32, exe po 83c2928), `assemble_middle`:
  1. Uchwyty 5560/5570 na linie nośnej przy słupie środkowym nie trafiają w linę (`middle_clamp( ..., clamp, towards )` - sprawdzić
     punkt `clamp` / `clampchord` i oś liny; może zero modelu vs środek, może wysokość z cięciwy zamiast z przęsła).
  2. Uchwyty na końcach V (a, b) siadają w punkcie mocowania liny nośnej (podwieszenie) zamiast na końcu V - sprawdzić `messengerat`
     / `a`, `b` przekazywane do `middle_clamp` (czy nie ropes[ 1 ]).
  3. 6410 siada między dwoma przewodami jezdnymi (`wiremiddle` = oś przewodów). Ma być: V w jednym przęśle chwyta przewód 1, V
     w drugim przęśle przewód 2 (przewody z przęsła: `catenary_span_point( span, along, false, point, index )`, index = side).
- Dokument przeglądu (Docs) zaktualizowany do 23:25.

## START TUTAJ – 2026-12-04 23:00 – poprawki po oględzinach Jana: kausze, 5440 przy wysięgniku, linki 6601 / 6605 (exe NIESPRAWDZONE)

- 5440 na linkach wysięgnika (linka V i ramiona 106x, `vee_clamp`): lina wzdłuż X modelu, jak przy wieszakach (było Y - obrót 90°).
  5440 przy wieszakach przęseł były dobrze (Jan).
- Kausze 6301 + złączki 6311 obrócone o 90° wokół linki: na wieszakach przęseł (`hanger_thimbles`) i u góry linki V / ramion -
  kausza w płaszczyźnie przewodu (liny) i linki, sworzeń w poprzek przewodu. Na dole V w 4210: kausza w płaszczyźnie wysięgu,
  sworzeń wzdłuż toru, obie żyły razem przez 6311, ramiona rozchodzą się nad złączką. Zwykła linka od uchwytu liny do 4210 bez
  zmian (Jan: dobra).
- Linki połączeń prądowych (`connector_cable`): przez tuleję 6601 / 6605 płasko wzdłuż przewodu przez całe 40 mm, między tulejami
  krzywa styczna do tulei (zawraca łukiem, gdy następna tuleja jest w tym samym miejscu przęsła), między łańcuchami wygięta w górę.
  Wszędzie: 0640, 0642 / 0648, 0650 / 0652, linki odłączników. 0640 bez łącznika 9861-1 nad łańcuchami ("pająk") - linka od zacisku
  do zacisku: przewody / liny łańcucha "up" - łuk - liny łańcucha pracującego - jego przewody. `connector_drop` usunięte.
- Kausze, złączki i uchwyty linek wysięgnika: tekstura `druty_osprzet_*` wg stanu przęsła, które rysuje bryły linek (za
  podwieszeniem, przy ostatnim - przed nim), nie łańcucha; `cord_fitting_skin` czyta bity DamageFlag (4 czarne -> used, było new).
- Izolator sekcyjny żywiczny wg 53-0439 (13-0438 - nowszy izolator, to samo mocowanie): z każdej pary uszu 7500 dwie linki do
  uchwytu 5440 na linie, 0,17 m dalej od środka niż uszy (ZAŁOŻENIE z rysunku), kausze 6301 + 6311 na obu końcach (8 + 8),
  tekstura wg stanu przęsła. Kausza w uchu 7500 w pionowej płaszczyźnie linki (ZAŁOŻENIE). Exe niesprawdzone.
- 0640 omija wieszaki obu łańcuchów (`connector_clear_of`, `catenary_span_hangers`): przesunięcie wzdłuż przęsła co 5 cm do 1,5 m,
  min. 0,35 m od wieszaka; w testach nie sprawdzone (przęsła atrap bez geometrii).

## START TUTAJ – 2026-12-04 22:40 – uchwyt 6410-05 na dole V kotwienia środkowego (exe NIESPRAWDZONE)

- Bryła zastępcza na przewodzie w połowie przęsła zastąpiona modelem Jana `6410-05` (KUCA 6410-5 = L70-Djp100, karta 63-0406
  poz. 9; 6410-06/07/08 = L95/L120/L150 – nieużyte, lina kotwienia środkowego to L70). Model: zero w osi przewodu jezdnego,
  przewód wzdłuż X, punkty `wire_start` / `wire_end` ±4,5 cm i 3,04 cm nad przewodem – tam lina kotwienia. V: krzywa od zacisku
  5560/5570 do `wire_start`, odcinek prosty przez uchwyt, krzywa od `wire_end` do drugiego zacisku. Jeden uchwyt na stronę
  (karta: 6410-5 ×2).
- Kod: `middle_part` (część z modelu, X wzdłuż, Z w górę), `plan_direction`, `wire_parallel_clamp` w `catenary_scene.cpp`;
  `middle_clamp` korzysta z `middle_part`. Testy te: kotwienie środkowe +2 części (0416 – 8, rozebrane – wparts + 8).
- Poprawki przeglądu wg Jana: 6411-01 jest od 25.10 (przekładka w kotwieniu ciężarowym), atlas `siec` ma już 4 warianty zużycia,
  7110-cro / 7120-cro działają i zostają – wykreślone z braków (Docs, STAN, ZADANIA, MODELE).

## START TUTAJ – 2026-12-04 22:30 – zaciski połączeń prądowych 6601 / 6605 z modeli, linka 9815-9 L185 (exe NIESPRAWDZONE)
- Modele Jana 22:16: 6601-01 (przewód jezdny) i 6605-01 (lina): zero w osi przewodu / liny, "wire_1" = tuleja na linkę (6601: 20,45 mm
  nad przewodem, 6605: 18,17 mm pod liną), przewód i tuleja wzdłuż X modelu, model pionowo („może będzie pasować, jak nie - stuninguje”).
- Kod: `connector_barrels` przesuwa przekrój (przewody w górę, liny w dół do tulei), linki kończą się w środku tulei; `connector_clamp_at`
  - lista `connector_clamps` (model) albo bryła zastępcza bez listy (liczniki trójkątów w testach). Łączniki 0640, połączenia 0642 / 0648,
  0650 / 0652 (przewód rozdzielczy - 6605 pod nim), linki odłączników do łańcuchów i do przewodu rozdzielczego. Modele stawia
  `connector_clamp_models` w części przęsła (span_parts), tekstura druty_osprzet_<stan drutów łańcucha>, 120 m.
- kConnectorRadius 6,3 -> 10,6 mm: 9815-9 = L185 Cu miękka, 321 drutów 0,85, średnica 21,2 mm (tom 6 s. 46, karta 26-9815) - wchodzi w tuleję Ø22.
- 6303-7 (Jan 22:17): NIE ROBIMY - „chuj wie co to robi, tak małe, że nie będzie widać”.
- Zostaje: 9861-1 (łącznik w szczycie łuku), kierunek wejścia linki w tuleję (dziś do środka tulei z dowolnej strony).
- Test te: „laczniki 0640: zaciski 6601 4, 6605 4” (w warunku testu łączników).

## START TUTAJ – 2026-12-04 21:50 – linki ramion 106x na linie, uchwyty równoległe 5560 / 5570 kotwienia środkowego (exe NIESPRAWDZONE)
- `vee_cords` ogólniej: pary ról R / R_2 z jednego ucha na linie nośnej (cord / cord_2, arms_cord.N / arms_cord.N_2) - linka V; linki
  ramion pojedyncze (arms_cord.N, para ramion 106x - każde pionowo) - `single_cord_path`: kausza + 6311 w uchu 4210 na ramieniu, na linie
  5440 z kauszą i złączką. Koniec na linie z przęsła po swojej stronie (`vee_on_rope`, count 1). „Na linie” = Y/Z jak lina nośna
  wysięgnika (input.messenger, `on_messenger` 2 cm) - linki ramion do otworów ukośnika (1054 itp.) bez zmian.
- Kotwienie środkowe (karta 63-0406 poz. 8): 6 uchwytów równoległych na linie nośnej (2 przy słupie środkowym / dźwigarze, 4 na końcach
  V) z modeli - 5560-01 w sieciach o kodzie 4 i 10, 5570-01 w pozostałych (`middle_clamp_part`); model: lina nośna wzdłuż X od zera do
  "wire_1_end" (9 cm), lina kotwienia 3 cm niżej - środek uchwytu w punkcie dawnej bryły. Lina kotwienia nadal kończy się w osi liny
  nośnej (nie 3 cm niżej). 6410 (złączka V na przewodzie) dalej bryłą.
- Jan 21:55: „musisz czytać karty z katalogów” - o zastosowanie części nie pytać, szukać w kartach. OCR tabel tomów 1, 2, 4
  (`z- KATALOG n -z.pdf`, dolna część strony, tesseract --psm 6) słaby, ale wystarcza do znalezienia numeru karty.
- 5570 (tom 5 s. 100, BN-81/9317-12): wyk. 5 = 120-70, wyk. 6 = 120-95; kotwienie środkowe 0406 - 5570-5, odgromniki 0684 - 5570-6, 0683 -
  5560-5. ZAŁOŻENIE: modele Jana 5570-01 / -02 = wyk. 5 / 6 (5560-01 = 5560-5). Odgromnik: uchwyt równoległy z modelu (`parallel_clamp`,
  5560-01 w sieciach 4 / 10, inaczej 5570-02), linka 9812-6 zaczyna się 3 cm pod liną nośną (wire_2 modelu).
- 5340 (tom 5 s. 87, uchwyty równoległe podwójne, ucho Ø12): jedyna karta - 33-0565 „Dodatkowy przewód jezdny z podwieszeniem” (zespoły
  specjalne, tom 1 s. 164): krótki dodatkowy przewód 9871-1 (24 / 30 / 35 / 40 m, końce odgięte) przy przewodzie jezdnym, spięty 4 x 5340-1
  (0,15 m i 0,10 m od końców wg rysunku), wisi na dwóch odwróconych V z linki 9811-1 (po 2 x 1,00 m): na linie 5440-7 z kauszą 6301 i 6311,
  na dole kausze w uszach 5340. Nowa funkcja (edytor + przęsło) - na listę, jeszcze nie robione. Modele 5340-01/02: zero w uchu,
  "wire_1" / "wire_2" w osiach przewodów (19,6 mm rozstawu, wyk. 1 - 5 mm różnicy wysokości).
- 5210 (tom 5 s. 81, złączka przewodu jezdnego śrubowa KUCA 5210-3, 170 mm, 6 x M12): w tabelach kart tomów 1, 2, 4 nie znaleziona -
  złączka do łączenia przewodu jezdnego (naprawy, łączenie odcinków). Jeszcze niepodpięta.
- Stary Kolprojekt, karta 0601 (Jan 21:55): połączenia prądowe bez 6601 / 6605 - linka przez oczko i zacisk mostkowy. Przy połączeniach
  starej normy zrobić osobno (najpierw odczytać kartę).
- 6601 / 6605 (tom 5 s. 180 / 181): tuleja Ø32 / Ø22 wewn., 40 mm, na linkę łączącą zaprasowaną, hak na przewód (6601: Djp100 / 150,
  a 21 / 22, b 9 / 10, R 6 / 7) albo linę (6605-6 L95-L120: a 33, b 14,5, R1 8, R2 6,5; 6605-8 L150: 36, 17, 11, 8). Linka 9815-9 wg
  traction_supports.txt to L185, a kConnectorRadius w kodzie 6,3 mm („ok. 95 mm2”) - do wyjaśnienia.

## START TUTAJ – 2026-12-04 21:35 – złączki 5270-03 i ściski 5290-01 z modeli (exe NIESPRAWDZONE)
- Modele Jana (21:28): 5270-03/05/06 i 5290-01 stoją pionowo, zero między dwiema linami, liny wzdłuż Z modelu, jedna w +X, druga w -X
  (jak 6311). 5270-03 zmieniony o 21:28 - wzięta nowa wersja.
- Lina stalowa przy kauszy 6305: dwa 5290-01 (cord_thimble, Steel) zamiast prostopadłościanów. Koniec odciągu sieci na linie nośnej
  (cord_on_messenger): dwie 5270-03 w miejscu dawnych prostopadłościanów, lina nośna w +X modelu, odciąg w -X; 6303-7 dalej bez modelu.
  Jan 21:20: zamiast próbować 5270-03 na stali (a 18 mm, pod L35) od razu zrobił 5290. 5270-05/06 jeszcze nieużyte.

## START TUTAJ – 2026-12-04 21:00 – linka V wysięgu pomocniczego jedną linką, kausza 6305 na linach stalowych (exe NIESPRAWDZONE)
- Źródła: Kolprojekt 2003 (`z- KATALOG 3 -z.pdf`, karta 23-1280: poz. 29 / 32 / 33 przy linie, 10 / 29 / 33 na dole; 6309-3 przekreślone,
  wpisane 5440-6, na 1201-1206 „5440-7(6)”) i stary 13-0935 (kolprojekt1.pdf s. 261: 6301-1 ×3, 6309-1 ×2, 6311-1 ×3; lina 9832-2:
  6305-1 ×2, 5290-1 ×4). Jan 20:36: patrzeć raczej w nowe katalogi (= `z- KATALOG 1..6 -z.pdf`, ok. 2003).
- Linka V (role cord + cord_2 z jednego ucha 4210, solver bez zmian): `vee_cords` w catenary_scene.cpp robi JEDNĄ linkę - uchwyt 5440
  (wg przekroju liny nośnej typu łańcucha, ucho z modelu "eye") na linie po obu stronach, w nim kausza 6301 + 6311 + kutasik, na dole
  kausza 6301 w uchu 4210 w płaszczyźnie V (sworzeń wzdłuż wysięgu), obie żyły przez 6311 nad nią. Końce na linie: z przęseł przed i za
  podwieszeniem (`catenary_span_point`, przy dwóch linach - bliższa uchwytowi), bez przęsła - jak dotąd ±rozsuw w osi X wysięgnika.
  Podwiązany odciąg (w budowie) bez zmian (zostaje jedna linka). W testach przęsła są atrapami - końce z liny przęseł NIESPRAWDZONE.
- Liny stalowe z bryłą (9832-02, promień >= 4 mm): kausza 6305-01 (tip 53,15 mm z modelu, oś liny na obwodzie 24 mm - ZAŁOŻENIE) i dwa
  ściski 5290 jako prostopadłościany (odstęp 7 cm - ZAŁOŻENIE) zamiast złączki; tekstura jak 6301 (druty_osprzet_*, potwierdzone).
- Miedź nowa ciemniejsza (Jan 21:12): 0,89 0,59 0,50 = #E39680 (było #F5A38A) w catenary_span.cpp i data/traction_materials.txt - na G: już podmienione.
- Tekstura 6305 (Jan 21:11): cała drobnica na linki i druty z jednej tekstury druty_osprzet_*.
- `cord_ends` (wolna funkcja zamiast lambdy cord_span), `cord_end_style_of` (6301-01 / 6301-02 / 6305). Test te: „linka V (1281)”,
  „odciag linowy 9832-2 (0931)”.

## START TUTAJ – NA POCZĄTKU PRZYPOMNIEĆ (Jan 2026-12-04 00:35)

- Przy najbliższej okazji przypomnieć: do 0568 (uchwyty odległościowe) trzeba zrobić 6421.

## START TUTAJ – 2026-12-04 02:05 – kausze wieszaków, tekstura kausz linek wg drutów (exe NIESPRAWDZONE)
- Wieszaki: na obu końcach (ucha 5420 / 5440) kausza 6301-01 na pręcie ucha (środek 5,5 mm od środka otworu w stronę wieszaka,
  płaszczyzna poprzeczna - otwór ucha wzdłuż przewodu w modelach), złączka 6311, kutasik 6 cm; w partii przęsła (clamp_taking::
  hanger_thimbles). catenary_fitting_place ma "up" (dotąd zawsze pion). Ścieżka liny wspólna: catenary_thimble_path (span.cpp).
- Kausze / złączki linek wysięgników: tekstura druty_osprzet_<stan drutów łańcucha>, nie wg zużycia wysięgnika (Jan 01:34).
- JUTRO (Jan 01:39): V w wysięgnikach z wysięgnikiem pomocniczym podpiętym przez 4210 do liny nośnej - nie trafia w linę na mocnych
  załamaniach i źle się rysuje: w rzeczywistości jedna kausza na dole przy 4210, przez którą przechodzi linka od liny nośnej do liny
  nośnej (dotąd dwa obiekty 4490 rozciągane). Przejrzeć katalogi i zrobić jak w rzeczywistości. Stal 10 mm - kausza 6305.
- Połączenia prądowe (0640/0642/0648/0650/0652, linki odłączników): bryły zastępcze 6601 (przewód jezdny), 6605 (lina, 6605-8 na
  przewodzie rozdzielczym), łącznik 9861-1 - Jan pytał, jakie modele trzeba zrobić. Jan 01:51: zrobi je, przerabiając istniejące
  modele (bez nowej tekstury; 5380 / 5520 / 5430 "prawie by pasowały, ale to nie to") - czekać na modele, potem podpiąć linki w punkty.

## START TUTAJ – 2026-12-04 01:45 – kausze, złączki, kutasiki na linkach; linka Y z kąta zacisku (exe NIESPRAWDZONE)
- Linki Cu / brąz z bryłą (solid > 0, nie stal) w wysięgnikach i odciągach: na każdym końcu w uchu kausza 6301-01 (linki do ~5 mm)
  albo 6301-02 (L35), lina obiega ją po r + r1, dwie żyły przez złączkę 6311 (skalowana od linki 4 mm - ZAŁOŻENIE), kutasik 6 cm
  (catenary_scene.cpp: cord_thimble, cord_on_messenger). Koniec, w którym linka przechodzi w następną (4270) - bez kauszy; rope_end /
  rope_upper odciągów na linie nośnej: lina wzdłuż liny nośnej 35 cm + 2 zaciski zastępcze (6303-7 / 5270-3 bez modeli); rope_tie
  i za krótkie linki (< 2 x zapas) bez zmian. Druga kausza w tym samym uchu przesunięta wzdłuż sworznia. Modele w druty_osprzet_<zużycie>,
  zasięg do 120 m. Płaszczyzna kauszy pionowa przez linkę - Jan sprawdzi w exe.
- Linka Y (Jan 01:22: szła w górę i łamała się do pierwszego wieszaka): clamp_taking::bend_y - od y_end prosto do pierwszego wieszaka
  na lince, z łukiem 0,25 m wychodzącym w kierunku y_start -> y_end zacisku.
- Jutro: stalowa lina 10 mm (odciąg linowy 09xx, 9832-02) - kausza 6305 (model Jana).

## START TUTAJ – 2026-12-04 01:10 – poprawki po teście exe Jana (exe NIESPRAWDZONE po poprawkach)
- Uwagi Jana z exe (00:59): miedź nowa za mało błyszczy, wieszaki (poza Y) obrócone o 90°, chomątówek / pętli / kutasików brak,
  uchwyty odległościowe wpadają w wieszaki, lina Y przy 5520 połamana, dziury na końcach drutów.
- Zrobione: miedź nowa jaśniejsza i bardziej błyszcząca (catenary_span.cpp domyślne + data/traction_materials.txt - kopię w
  G:\Maszyna2510\data trzeba podmienić); 5420 / 5440 stawiane place_along_x (drut wzdłuż X modelu); linka Y przycinana do
  y_end zacisku 5520 (clamp_taking::trim_y) zamiast doginania; uchwyt odległościowy w połowie między najbliższymi wieszakami;
  zaślepki końców: build_solid (koniec niedzielony z innym odcinkiem), odcinki ogranicznika rozjazdowego, tensioner_rope_solid
  (wszystkie add_tube - linki, odciągi, łączniki).
- Jan 01:10: "odciągi" = odciągi sieci (dział 0300, karty 0311-0324, assembly pulloff*: lina 9811-03 Cu 35 od ucha na słupie /
  izolatora 7020 przez uchwyt ramion 4270 do liny nośnej). Drobnica wg notatki w traction_cantilevers.txt: kausza 6301-3 (model
  6301-02) przy uchu, końcówka na linie nośnej 6303-7 + zaciski 5270-3 (bez modeli). Stal 10 mm (odciąg linowy 09xx, 9832-02) -
  "chyba 6305", Jan zajmie się tym jutro (model).
- Dalej: chomątówki 6301 + złączka 6311 + kutasik na końcach linek (linki wysięgników z solid > 0, odciągi) - Jan 01:00:
  "a i dla odciągów też byś ogarnął drobnicę"; przegląd katalogów (OCR /home/claude/scripts/ocr2.py) gdzie co idzie.

## START TUTAJ – 2026-12-04 00:45 – drobnica z modeli w bryłach przęseł: uchwyty wieszaków 5420 / 5440 (exe NIESPRAWDZONE)

- Jan 00:13: droga „trudniejsza” - osprzęt przęsła z modeli zlepiony w JEDNĄ bryłę przęsła z teksturą (nie tysiące modeli).
  Tekstury `siec_trakcyjna/druty_osprzet_new / _used / _old (/ _extreme)`, 4 warianty jak wszystkie. 5420 zawsze wyk. 05.
- Modele Jana (components): 5420-05 (zero w osi przewodu, przewód wzdłuż Y, w górę, `eye` 47,5 mm nad osią, LOD0-3), 5440-02/03/06/07/08/09
  (zero w osi liny, w dół, `eye` -28,5 / -34,5 mm), 6309-02/03 (stały, LOD0-4) - 6309 jeszcze nieużyty (pytanie do Jana, kiedy 6309).
  KUCA 5440: -2 L25, -3 L35, -6 L95, -7 L120, -8 L150, -9 L185 (`rope_clamp_model`, najbliższy przekrój); 6309-2 L70-120, -3 L70-150.
- Kod: `world/catenary_fittings.cpp` (NOWY plik, dopisany do CMakeLists - odświeżyć projekt): `TModelsManager::GetModel`, submodele
  `<nazwa>_LOD0..3` (brakujący = poprzedni), trójkąty przez `GfxRenderer->Vertices/Indices` z `ParentMatrix`, `eye` z `offset()`;
  materiał `Fetch_Material` tylko gdy jest `textures/siec_trakcyjna/druty_osprzet_*.mat` (stan wg DamageFlag: 1 old, 2/4 used, 0 new).
  Rejestracja przez `catenary_fittings_register()` przy pierwszej bryle (testy: atrapa w mock_objects.cpp / sim_traction.cpp).
- `catenary_span.cpp`: `take_clamps` zdejmuje wire_clamp / rope_clamp z brył zastępczych (`span_fitting::on_y` - uchwyt na lince Y),
  koniec wieszaka przenosi do ucha; `fitting_build` składa części w układzie (x = góra × wzdłuż, y góra, z wzdłuż; model silnika
  = Blender (-x, z, y)) względem `m_origin`; `catenary_solid::textured` + `textured_material`; LOD osprzętu na całe przęsło
  `fitting_lod` (12 / 30 / 70 m, zapas 2 m), zmiana LOD = bryły przęsła od nowa. scenewalk: rysuje `textured` materiałem tekstury.
- 01:00 zaciski linki Y 5520-16/17/18 (KUCA CuNi2Si, L25-95 / -120 / -150 wg liny nośnej, `y_clamp_model`): w modelu lina nośna wzdłuż
  X od zera do `wire_1`, linka Y od `y_start` do `y_end` (Jan 00:24); +X w stronę podwieszenia, linka Y od podwieszenia kończy się
  w `y_end`. Tylko przy jednej linie nośnej. Hook `eye` zamieniony na `point( model, nazwa )` (dowolny pusty obiekt).
- 01:20 też 5310-01 (uchwyt odległościowy: przewody wzdłuż X, wire_1/wire_2 ±4 cm, zero w połowie), 5430-07 (zacisk dwóch lin: zero
  w osi górnej liny, `wire` 5 cm niżej, lina wzdłuż Y; łącznik `link` w tym miejscu usuwany), 5380-01 (ogranicznik 0561: zero w osi
  dolnego przewodu, `wire` 38 mm wyżej - odcinek przewodu nad nim wg tego punktu; `build_crossing_limiter(..., Clamps, Lift)`, nowy
  `fitting_kind::limiter_clamp`). Części z przewodem wzdłuż X modelu: `place_along_x`. 6309: Jan 00:31 „chuj jeden wie”, kiedy
  6309 a kiedy 5440 - zostaje 5440 wszędzie, 6309 nieużyty.
- Bez modeli albo bez .mat - prostopadłościany jak dotąd. Sprawdzone tylko jednorazowym testem (atrapa oka: 16 + 12 + 4 uchwyty,
  wieszak kończy się 47,5 mm nad przewodem); obrót / tekstury / UV - do sprawdzenia w exe.

## START TUTAJ – 2026-12-04 00:10 – grunt pod liną kotwienia środkowego co 4 m, zwisające kotwienia rozebranej sieci (exe NIESPRAWDZONE)

- `middle_ground` zmienione (Jan 22:58: co 4 m): `middle_ground <n> <h1..hn> <m> <h1..hm>` - przed i za środkowym, próbki
  `kMiddleGroundStep` (4 m) od słupa sąsiada w stronę środkowego, pierwsza pod urządzeniem, najwyżej `kMiddleGroundMax` (60); między
  próbkami liniowo (`middle_ground_at`), za ostatnią jak ostatnia. `chain::middle_ground` to `std::array<std::vector<double>, 2>`
  (bez `has_middle_ground`). Format z 4 liczbami z 23:30 wycofany (nigdzie niezapisany). Edytor próbkuje do końca leżącej liny.
- Kotwienie rozebranej sieci, które zwisa (całe / ucięte / w budowie; Jan 22:59: izolatory „snapują się” do dźwigni, dźwignia wisi
  idealnie równo): `anchor_hang` dostaje losowy skos dźwigni (±12° wokół pionu, ±6° wokół kierunku drutów, sole 13/14), a potem
  `anchor_plumb_chain` obraca każdy łańcuch do drutów (Wire.N, wyrównywacz, gałęzie, uchwyty krańcowe, końce drutów) wokół jego
  pierwszego zaczepu, tak że wisi pionowo - jak wahadło. Kotwienie stałe (łańcuch od przegubu) wisi więc teraz pionowo. Kotwienie
  środkowe bez zmian (lina jeszcze ciągnie, 75-80°). Test te „lancuchy z izolatorami zwisaja pionowo”.

## START TUTAJ – 2026-12-03 23:30 – zaległe (W przęsła, odciągi nóg bramek, lina kotwienia środkowego na gruncie), przewód Djp; 5340-2 czeka na skrypt (exe NIESPRAWDZONE)

- „W przęsła” (`tool.insert_spans`) domyślnie wyłączone; checkbox przeniesiony pod przyciski „Placing poles / Editing only” (widoczny przy
  stawianiu), napis pomarańczowy, gdy włączone (`render_insert_spans_toggle`).
- Odciągi nóg bramek (tylko ręcznie, Jan 01.12): wpis bramki `guy <słup 1|2> <6 liczb jak w podwieszeniu>` (`gantry::guys[2]`, do 4 na
  nogę), zapis w `write_gantry` po słupach. Noga jako słup dla `guy_place` (szerokość = width masztu wzdłuż toru, głębokość = length
  wzdłuż dźwigara, bez otworów - obejma 1550). Rysuje je pierwsze podwieszenie w łańcuchu, które stoi na tej bramce (zwis albo wprost
  noga): `gantry_guy_carrier` / `gantries_carried`, bryły w `Suspension.steel` + `guy_ends`. Zmiana/usunięcie bramki składa nosiciela
  od nowa (`reassemble_guy_carriers`). Edytor: wybrana bramka - „Odciągi nóg do ziemi” (`render_gantry_guys_ui`, „Od drutów” = od
  drugiego końca dźwigara). `render_pole_guys_ui` rozdzielone: suwak słupa + `render_guy_list_ui`. Bez łańcucha na bramce - nie rysuje się.
- Lina kotwienia środkowego rozebranego łańcucha na gruncie: wpis łańcucha `middle_ground <przed: pod urządzeniem> <przed: koniec>
  <za: pod urządzeniem> <za: koniec>` (nad główką przy słupie sąsiada, |h| <= 10); bez wpisu -0,50 jak dotąd. Leżąca lina idzie
  prosto od wysokości pod urządzeniem do wysokości końca. Edytor: „Lina kotwienia środkowego na grunt” (przy „Middle anchor left”,
  gdy lina może zostać) - `middle_rope_ground` bierze `ground_at` pod słupem sąsiada i w miejscu końca liny (liczonym jak w scenie).
- Przewód Djp (zad. 3): `contact_profile_edges` (D 12 / 14,5 skalowane z Djp 100: a 8,7, szyjka a-2,5, rowek 1,38 nad osią, 27°;
  14 krawędzi, pole 97 mm2), starty spód płaski: zaśniedziały 0,6 mm, czarny 2,5, przejściowy 1,2, nowy 0,3 (ZAŁOŻENIA na oko,
  `contact_wear` w catenary_span.cpp). `build_solid(..., contact_profile)`, `add_profile` w stałym pionie. Z bliska do
  `CatenarySettings.profile_range` (30 m, powrót do sześciokąta z zapasem x1,25+2 m), przełącznik `gfx.catenary.profiled_wire yes`
  w eu07.ini (Globals.cpp; domyślnie no). Zmiana nagłówków: catenary_network.h, catenary_span.h (+ suspension.h, editormodecatenary.h).
- 5340 wyk. 2 (Kolprojekt cz. 5 s. 87, karta 40-5340, nr E-5340-2, 0,90 kg): wyk. 1 = BN-69/9317-74 (szczęka środkowa z dołem w V,
  przewody 5 mm różnicy wysokości, z boku schodek u dołu); wyk. 2 - szczęka środkowa z płaskim dołem (trapez), obie szczęki zewnętrzne
  i noski na jednej wysokości (jak niższy przewód wyk. 1), z boku pełny prostokąt bez schodka; 90 x 38, ucho Ø12, M10x55, 19 między
  przewodami bez zmian. Skryptu osprzet_bn_2.py nie ma w repo ani w tym czacie - czeka na plik od Jana.
- Testy: ts „odciagi nog bramki i grunt pod lina kotwienia srodkowego”, te „odciagi nog bramki ...”, t „przewod Djp 100 ...” - OK;
  lina na gruncie sprawdzona jednorazowo (najniższy punkt -0,30 -> -1,80 przy -2,0 na końcu). GCC -fsyntax-only: catenary_span,
  Globals, catenary_scene, editormodecatenary OK. lang/editor_pl.po: 5 haseł - wgrać na G:.

## START TUTAJ – 2026-12-01 23:55 – betony 1701 / 1711 z nowych modeli (exe NIESPRAWDZONE)

- Jan 23:51–23:53: `slupy/1701-01..04` i `1711-01..04` - ta sama bryła, -0X to pozycja słupa na UV wspólnej mapy STŻ / ŻK (do wyboru),
  tekstury `siec_trakcyjna/stz_zk_1..4`. Stary `1701.t3d` usunięty z dysku - `pole 1701` stawia teraz `1701-01` (testy tsc).
- Dane: `pole 1701-0X` (jak dotychczasowy 1701), nowy `pole 1711-0X` (wierzch 8,21, głąb 0,21 / 0,45 na długości 9,50, wzdłuż toru
  0,21; ZAŁOŻENIA: mount_max 8,05, mocowania 03, odgromnik 7310-03 i uchwyty kotwień jak 1701), domyślna tekstura stz_zk_1, grupa
  p_concrete z nowymi nazwami. Jan: wymienne fundamenty betonowe na osobnej teksturze - później.
- 2026-12-03 01:30 ZROBIONE (1-3 z listy na jutro):
  1. fundament wylewany - wpis "foundation <wykonanie 0-4> <tekstura 0-4>" w podwieszeniu (wpis, który stawia słup) i kotwieniu z własnym
     słupem (parse_foundation / write_foundation); scena podmienia końcówkę "-0K" modelu i "_K" tekstury z danych słupa
     (foundation_variant w catenary_scene.cpp), tylko gdy słup ma foundation_skin (fundamenty palowe bez zmian); 0 = jak w danych.
     Edytor: dwa combo pod odciągami (render_foundation_ui), keep_lifted je przenosi. Bramki/półbramki (1314/1315) - gdy Jan
     usunie fundamenty z modeli.
  2. odciąg nowego kotwienia: anchor_guy dostaje kierunek końca łańcucha (przedostatnie -> ostatnie podwieszenie), więc idzie wzdłuż
     toru; bez niego jak dawniej (od "toward").
  3. izolator sekcyjny: "skin <tekstura>" po "at" we wpisie "insulator"; bez niego tekstura wg "state" łańcucha (0 siec_new,
     2 siec_used, 1 siec_old - wire_state_skin); edytor: combo „Tekstura izolatora”. span_part ma parametr Skin (domyślnie siec_new).
  Test: test_suspension „fundament wylewany ... i tekstura izolatora sekcyjnego”. 16 napisów w editor_pl.po (G: zgrany, md5 ok).
- 2026-12-03 DALEJ (kolejność do ustalenia z Janem):
  - presety regulacji (górne/dolne mocowanie, odsuw, pochylenie, pole_lift) - zapis presetu z panelu, aktywny preset dla nowych
    słupów, ręczny przycisk „zastosuj” na zaznaczonych / łańcuchu, kopiowane (nie linkowane). Pytania do Jana: co znaczy „odsuw”
    (oś słupa od toru czy przesunięcie wysięgnika/liny), gdzie trzymać (profil użytkownika czy plik scenerii), filtr typu słupa/karty.
  - liny przez wkładki chomątkowe proceduralnie: ścieżka wkładki (łuk r + r1, styczne nogi do szczeliny), lina wraca wzdłuż siebie,
    zaciski 5270 (9317-09) / 5640 (9317-39) co kilka cm, kutasik za ostatnim; pętle wieszaków (6309, 5440), linek ramion, końcówki
    6306. Z bliska, dalej prosta lina. Pytania: geometria z wymiarów karty czy punkty w modelu, wygląd kutasika, start od odciągów
    sieci (0311-0326, 0331).
  - przewód profilowany Djp zamiast sześciokąta (add_prism w catenary_network.cpp): przekrój ~12-14 pkt (Kolprojekt t. 6 26-9871:
    D 12 / 14,5, a 8,7, (a-b)/2 >= 1,25; rowek ok. 1,38 nad osią, dolna ścianka 27°), stały pion, wytarcie od pantografów wg stanu,
    LOD (dalej sześciokąt); przełącznik gfx.catenary.profiled_wire w eu07.ini, domyślnie wyłączony.
  - 5340 (BN-69/9317-74) drugie wykonanie wg innej normy - Kolprojekt cz. 5 s. 87 (z- KATALOG 5 -z.pdf w E:\SYF\INNE\PDF\Katalog ESN).
  - osprzęt z kart (skrypty Blendera w czacie: osprzet_bn.py, osprzet_bn_2.py - poprawione 43/50/74, kuca_osprzet.py, kuca_6309.py):
    Jan robi UV i maluje; potem wpisy do danych (zera: oś przewodu / liny). Numery katalogowe: 5270=9317-09, 5310=9317-21,
    5320=9317-50, 5340=9317-74, 5350=9317-113, 5360=9317-40 (5350/5360 Jan wydziela z modelu izolatora sekcyjnego), 5380=9317-43,
    5400=9317-08, 5420=9317-11, 5500/5560/5570=9317-12, 5590=9317-38, 5630=0325-24, 5640=9317-39, 6301=9317-07, 6302=9317-73.
    Materiały: brąz BA1032/BK331 - szczęki 08/09/12/38/39/43/50/74, KUCA 5210/5520-6..8/5550/6410; miedź - 9317-11, -73, kabłąk
    9317-09, KUCA 5430/5440/5450/6306/6309/6311; CuNi2Si - 5520-16..18; stal ocynk. - 5630, 6305, śruby; A2 - śruby KUCA.
  - zaległe: łuki i opalanie pantografu (zad. 1-3), „W przęsła” domyślnie wyłączone, punkty guy_N w modelach słupów, odciągi na
    nogach bramek, 4750 pod odłącznik, lina kotwienia środkowego 0,50 pod główką bez gruntu, sprawdzenie w exe ostatnich zmian.
- 2026-12-02 00:22: tekstury fundamentów wylewanych są na G: - `siec_trakcyjna/fundamenty_lane_1..4` (.mat / .tga, bez .dds). Modele
- 2026-12-02 01:10: fundamenty wylewane podpięte (Jan 00:50: 1311 słupy pojedyncze, 1314 nogi bramek, 1315 słupy przestrzenne kratowe typu 1901; na razie tylko 1311 w wykonaniu 01 pod 1701/1711, 1617 i 1665-1667). Nowy klucz słupa `foundation_skin <tekstura>` (cantilever_pole; scena bierze go dla fundamentu podwieszenia i słupa kotwienia, bez niego "none" jak dotąd). 1701/1711 po korekcie Jana (00:41): wierzch 8,00 / 8,75, spód -0,75 (1,20 m w gnieździe 1311-01, którego głowica jest 0,45 nad główką), mount_max 7,84 / 8,59. Nowe 1665-01/1666-01/1667-01 i 1617-15 na 1311-01 (grupy p_ibeam_cast, p_lattice_cast); stare nazwy 1665-1667 stawiają model -01 na palach 1492-01 jak dotąd. 1617-15: mocowania jak 1611-15 (ZAŁOŻENIE). Testy: +1 część (fundament) w test_scene, wierzch 8,00 w test_editor. Dalej: 1314 pod bramki, 1315 pod 1901/1905-07/ESN, wykonania 02-04, wybór tekstury fundamentu.
- 2026-12-02 01:09 NA JUTRO (Jan): dwa OSOBNE wybory przy słupie - (1) wykonanie fundamentu 1311-01..04 (model: 01 szlak, 02 międzytorze, 03 peron niski, 04 wysoki) i (2) tekstura fundamentu fundamenty_lane_1..4; bez wpisu jak teraz (01 + lane_1). Na razie TYLKO słupy indywidualne (1311). Bramki i półbramki mają fundamenty wklejone w modele - Jan je z nich usunie, wtedy podpinamy 1314 (nogi bramek) i 1315 (przestrzenne kratowe 1901/1905-07/ESN) tak samo. Można wzorem wyboru wariantu słupa (1701-01..04).
- 2026-12-02 01:25 BŁĄD (Jan): automatyczny odciąg przy tworzeniu kotwienia staje prostopadle do toru, ma równolegle. Przyczyna: anchor_guy (editormodecatenary.cpp) liczy kierunek od słupa od punktu `toward` = przewód na najbliższym podwieszeniu łańcucha; gdy słup kotwowy stoi na wysokości tego podwieszenia, ten punkt leży w poprzek toru. Propozycja: kierunek wzdłuż końca łańcucha (przewód przedostatniego -> ostatniego podwieszenia, od łańcucha na zewnątrz), dotychczasowy tylko gdy łańcuch ma jedno podwieszenie. Już postawione odciągi zostają - obrót suwakiem w panelu. Izolator sekcyjny: tekstura zawsze fitting_default() (siec_new), bez wyboru i niezależnie od stanu drutów. NA JUTRO (Jan 01:23): tekstura izolatora sekcyjnego automatycznie wg stanu drutów łańcucha (jak reszta osprzętu przęsła: siec_new / _used / _old / _extreme), plus ręczna zmiana per izolator (np. gdy ktoś go wymienił na nowy) - opcjonalny dopisek wpisu "insulator", bez niego automat.
  fundamentów Jan wyeksportuje później (skleja kilka wykonań) - wtedy: wymienny fundament przy 1701 / 1711 (i innych nie-palowych),
  tekstura fundamenty_lane_N osobno od słupa. Założenia z 23:00 (ESN-541/542) Jan potwierdził 22:56.

## START TUTAJ – 2026-12-01 23:40 – śnieg na słupach (shader pyłu), exe NIESPRAWDZONE

Jan 23:25: bez narastania (pogoda w MaSzynie przeskakuje porami roku), plamy śniegu na słupach, wiatr nie jest potrzebny, param_dust
może otworzyć na inne modele. Zrobione:
- `dust.glsl` (ogl46 = vk14) `snow_amount()`: wierzchy (dość płaskie, smoothstep 0,35–0,9 normalnej w górę), ściany od strony
  nawietrznej, zawietrzne i spody prawie nic; strona zawiania z bardzo wolnego szumu (jeden kierunek na obszar `snow_region`, domyślnie
  1500 m, okres szumu dzielony całkowicie); przy ziemi +50% (zaspy, wysokość nad szyną jak w pyle); własne plamy (szum pyłu
  przesunięty), ostre krawędzie (smoothstep 0,2–0,55). `mat_normalmap_specgloss.frag` (oba) po pyle: kolor, mniej połysku/metalu/odbicia.
- Te same modele co pył (części sieci same, inne z `param_dust` > 0 w .mat) - bez osobnego parametru.
- Włączanie: `Global.Season == "winter:"` i `gfx.catenary.snow yes` w eu07.ini (domyślnie no - stare scenerie bez zmian, zasada
  repo); `catenary_dust::snowing()`. Blok sceny: `snow_color`, `snow_params`, `snow_params2` (gl/ubo.h, rozmiar 1056 -> 1104, oba
  common.glsl). Ustawienia w `data/traction_dust.txt` (`snow_*`, opis w pliku; wgrane na G:).
- Sprawdzone: ci_shadervalidator (glslang z ref/glslang) - wszystkie shadery OK; GCC syntax-only catenary_dust, Globals,
  opengl46renderer. vulkan14frame.cpp nieskompilowany (brak podmodułów Vulkana), tylko woła setup_scene jak dotąd.
- Do sprawdzenia w exe: czy plamy nie za duże / za białe, czy strona zawiania się nie przełącza w złym miejscu stacji (granica obszarów).

## START TUTAJ – 2026-12-01 23:00 – półbramki ESN-540 z osobnych słupów i dźwigarów (exe NIESPRAWDZONE)

- Modele Jana 22:47: słupy `slupy/ESN541-<wys 01..03>-<głowica 01..04>` (jeden pivot mount_1 po -X: 0,3156 od osi, 7,113 / 7,513 / 7,910;
  wierzch 8,76 / 9,16 / 9,56), dźwigary `dzwigary/ESN542-01..03` (zero w pivocie, w modelu wzdłuż -X, 6,2 / 7,7 / 9,2 m od mocowania).
- Kod: `turn` masztu działa dla każdego słupa bramki (wcześniej tylko półbramki z dźwigarem w modelu; inne maszty turn nie mają, więc bez
  zmian), nowy klucz `turn` dźwigara (obrót modelu wokół pionu przez zero). ESN-541 i ESN-542 - oba `turn 180`.
- Dane: 12 mast ESN541-*, 3 beam ESN542-* (single, zwisy ESN-544,4840), grupa g_esn541, uchwyty kotwień 4570. ZAŁOŻENIA: span = cała
  długość dźwigara (wysuwu zwisu Jan nie podał), mocowania wyk. 04, `through` tylko żeby pojedynczy dźwigar nie dawał błędu (pivot jeden).
  Stare polbramka_esn540_* (jeden model) zostają, grupa g_esn540 opisana jako stare. Test te „polbramka ESN-541”.

## START TUTAJ – 2026-12-01 21:30 – odciągi prętowe słupów do ziemi i słup wyżej / niżej (exe NIESPRAWDZONE, NIE ZACOMMITOWANE)

Jan 20:36–21:02: odciąg ręcznie na dowolnym słupie (do 4: najczęściej jeden, często po jednym z obu stron, bywa podwójny z jednej -
głowica dwuprętowa 1331), przy kotwieniu z automatu; środkowe i bramki tylko ręcznie (na bramkach jeszcze nie ma); starych kotwień
nie ruszać. 161x i 166x mają w sobie otwory pod odciągi (166x: Ø25, ~1,0 / 1,27 m pod wierzchem, Katalog Konstrukcji Stalowych s. 7,
wyk. 3, 4, 14; 161x - dwie wysokości), obejma 1550 raczej pod betony STŻ / ŻK, strunobetony nie wiadomo. Pivoty `guy_N` w modelach
słupów Jan zrobi przy LOD-ach.
- Wpis (podwieszenie, które stawia słup, i kotwienie z własnym słupem): `pole_lift <m>` (±3, słup z fundamentem, top, mount_max /
  mount_min o tyle; wysięgnik na wysokości drutów) i do 4× `guy <kierunek°> <odległość> <wysokość> <22|35> <izolacja 0|1> <otwór 0-4>`.
  Kierunek w planie: 0 = +X scenerii, 90 = +Z. Odległość w poziomie od ucha na słupie do ucha na głowicy (jak 8100 / 4400 / 5400 na
  kartach). Głowica na główce szyny + pole_lift + wysokość. Karta z nośności i odległości: 22 kN - 1560 (5,40), 35 kN - 1550 (8,10),
  poniżej 6,25 m - 1540 (4,40); pion 7,10; poza ±0,20 w poziomie (nakrętka rzymska) uwaga w logu.
- `traction_supports.txt`, słup: `guy x y z` (do 4) - otwory w układzie modelu słupa; bez nich obejma 1550 na licu słupa 7,10 m nad
  głowicą (najwyżej 0,15 m pod wierzchem, inaczej niżej i uwaga). Otwór 0 = najlepiej skierowany (przy równych wyższy).
- Słup grupy (parasol, zagnieżdżone): liczy się `pole_lift` i odciągi wpisu, który stawia słup (`pole_owner`, edytor:
  `catenary_scene_pole_owner`). `lifted_pole` (catenary_cantilever) + `entry_pole` w scenie: solver, odgromnik, odłącznik, uszynienie,
  LPN, słup kotwowy.
- Bryły ZASTĘPCZE (`guy_solid`): pręt, ucha, nakrętka rzymska, obejma (opaska + ucho), tuleje izolacyjne, głowica 0,5 m. Podwieszenie -
  `Suspension.steel` + `cord_lines` (rysuje przęsło łańcucha; poza łańcuchem nie rysuje się - uwaga w logu), kotwienie - `Anchor.rope`.
  Punkty końców: `guy_ends`, `catenary_guy_ends()`.
- Edytor: przy wybranym podwieszeniu ze słupem i w kotwieniu z własnym słupem `render_pole_guys_ui` (słup wyżej / niżej, odciągi:
  kierunek + „Od drutów”, odległość, wysokość głowicy, nośność, izolacja, otwór, usuń, dodaj). Nowe kotwienie (obie ścieżki:
  przęsło naprężenia i „kotwienie na końcu łańcucha”) - `anchor_guy`: odciąg w przedłużeniu kotwienia; na istniejącym słupie dopisany
  do wpisu, który go stawia (cofanie w tej samej grupie), chyba że ma już odciąg w tę stronę (±20°); na bramce nic. .po: 19 tekstów.
- Testy: ts „odciagi slupow i pole_lift”, te „odciagi: obejma 7,10 m…”. Ścieżka otworów (`guy x y z`) bez testu - brak danych.
- Do zrobienia: modele (lista Sheets), punkty `guy_N` w słupach, odciągi na nogach bramek, ew. 4 punkty 166x z karty do danych.
- Jan 21:25 - półbramki 1905–1907 (do danych, jeszcze nie wpisane): słup jak nowy 1901 (21:26: też 40×60 cm, prześwit 7,75 m), 40×60 cm; prześwit 1905 - 8,6 m, 1906 - 8,1 m,
  1907 - 7,3 m; dźwigar 6,5 m - największy wysuw zwisu 6,2 m, 10,2 m - 9,9 m; zwisy 4850.
- Jan 21:46–21:49: stare półbramki 1901 przeeksportowane jako `polbramka_1901-0X_{7-3m,10m,2x7-3m,2x10m}` (X - głowica fundamentu, 01
  najniższa, 04 najwyższa) + same słupy `slupy/1901-01..04` (jeszcze nieużywane); stare pliki `polbramka_1901_*` usunięte z dysku. Dane:
  16 wpisów mast `polbramka_1901-0X_*`, stare nazwy zostają i stawiają 01 (test te), grupa g_1901 z nowymi nazwami, uchwyty kotwień
  (traction_tensioners) dla nowych nazw. Wierzch zostaje 9,80 (uchwyty odciągów dźwigara wystają wyżej). Do starych 1901 (i ESN-540)
  NIE dopinać dźwigarów z katalogu - mają swoje. test_catalog: stara nazwa tego samego modelu nie musi być w grupie.
- Jan 21:56: same słupy `1901-01..04` jak zwykłe słupy - wpisy `pole 1901-0X` (0,40 wzdłuż toru × 0,60, wierzch 9,80, mocowania wyk. 04;
  ZAŁOŻENIA: mount_max 9,50, bez domyślnej tekstury - model ma Map -1), grupa p_1901, uchwyty kotwień jak półbramki; test te. Pliki
  traction_supports / catalog / tensioners wgrane na G:\Maszyna2510\data (CRLF, md5 zgodne; wcześniej = HEAD).
- Jan 22:05: półbramka new 1901 = słup `slupy/new_1901-0X` (głowica jak wyżej; pivoty mount_1 (0,164; 7,783) i mount_2 (-0,157; 7,783)
  wzdłuż dźwigara) + dźwigar `dzwigary/1910-01` (6,5) / `1910-02` (10,2) zerem w pivocie. Dane: mast new_1901-0X (width 0,40 wzdłuż
  dźwigara, length 0,60, height 8,66, mount 7,783, offset 0,164, through, wyk. 04 - ZAŁOŻENIE), beam 1910-1 / 1910-2 na nowe modele,
  span = największy wysuw zwisu 6,2 / 9,9; grupa g_new_1901; test te. Dźwigar na drugą stronę (T) dostaje offset 0,164 zamiast 0,157
  (7 mm). 1905–1907 - jak Jan wyeksportuje słupy (te same dźwigary 1910). Uchwytów kotwień na new_1901 jeszcze nie ma.
- Jan 22:12: new_1901 poprawione - pivoty symetryczne ±0,160; słupy 1905-01 / 1906-01 / 1907-01 (fundament palowy w modelu, pivoty 0,160
  na 8,635 / 8,135 / 7,335, wierzch 9,5 / 9,0 / 8,2): wpisy mast + grupy g_1905..g_1907, test te (1905 z 1910-2).
- Jan 22:13–22:15: ESN-540 - na razie wpisy dla obecnych modeli z dźwigarem (9 sztuk polbramka_esn540_<słup>_<dźwigar>, mount = spód
  dźwigara z modelu 6,567 / 6,967 / 7,364, semi 6,5 / 8 / 9,5, turn 180, zwisy ESN-544,4840; ZAŁOŻENIA jak 1901), grupa g_esn540, test te.
  Jan przeeksportuje: słupy w 3 wysokościach × 4 fundamenty + 3 dźwigary osobno - wtedy jak new 1901 (mast + dźwigar single z pivotu),
  obecne nazwy zostawić dla starych scenerii (alias jak polbramka_1901_*).
- Uchwyty kotwień (traction_tensioners, 4570 jak półbramki 1901) dopisane też dla new_1901, 1905–1907 i ESN-540 - Jan 22:17: 4570 jest pod słupy
  przestrzenne, raczej pasuje („jak nie będzie pasować, będziemy myśleć”). 1905–1907 tylko -01 (fundamenty palowe, bez różnych głowic).
- Jan 21:28: wyeksportuje same słupy 1901 new i 1905–1907 (bez dźwigarów); do zrobienia w kodzie - dopinanie do nich zwykłych
  dźwigarów z katalogu (bramka / półbramka złożona z takiego słupa i dźwigara z `dzwigary/`), bo takie złożenia też były.

## START TUTAJ – 2026-11-30 23:40 – suwaki zaokrąglane, wskaźnik 4 cm przed rurami; NASTĘPNE: łuki i upalenie pantografu

- Suwaki edytora sieci (`snapped(wartość, krok)`): odsuwy (też ±0,5 i zygzak) do 1 cm - suwak pokazywał 0,30, kontrola liczyła 0,31
  (przeciągnięte 0,3048 + mm z pomiaru od osi pochylonej). Też: lico słupa, wysokość przewodów, hk, kotwienia, izolatory w przęśle,
  podniesienie liny, bramki - 1 cm; długość przęsła, słup kotwowy od ostatniego - 10 cm; od kotwienia środkowego - 1 m, wydłużenie - 1 cm.
- Wskaźnik We: tablica 4 cm przed osią rur (było 1 cm; tabliczka nad rombem b/c wchodziła w ukośnik). Inne mocowania (nad ukośnikiem,
  na słupie, na słupku w ziemi) - czekają na źródła (Kolprojekt tom 4 karty 2010+).
- **Do zrobienia (Jan się zgodził 23:30-23:36):** (1) granica sekcji przy łuku z obwodu, nie z nazwy zasilacza (`catenary_arcing`
  `power != state.power`); (2) mostek ślizgiem: drugi przewód innego łańcucha pod ślizgiem (scene.cpp update_traction) -> połączenie
  w obwodzie w miejscu pantografu (prąd wyrównawczy, zasilanie wyłączonej sekcji, zwarcie z uszynioną i wybicie odpływu); (3) upalenie
  pantografu stopniowe: łuki dokładają wg prądu i czasu (umowne, traction_arcing.txt; jeden zjazd pod 800 A kilkanaście %, zwarcie
  dużo więcej, łuki od lodu osobny mały mnożnik), nadpalony - więcej iskrzenia i chwilowe zaniki, po limicie `dtrain_pantograph`;
  wyłącznik w eu07.ini. Bez przypaleń sieci (Jan: i tak zerowane przy starcie).
- **Do zrobienia (Jan 2026-12-01 00:01):** opcja „W przęsła” (`tool.insert_spans`, checkbox „Into spans” obok „Chain: a span from
  the last pole”, editormodecatenary.cpp ~8184) domyślnie wyłączona (`editormodecatenary.h`: `insert_spans{true}` -> false) i bardziej
  widoczna - np. obok przycisków „Placing poles / Editing only” na stronie słupów albo z wyróżnieniem, gdy włączona.
- **Do zrobienia (Jan 2026-12-01 00:14):** sieć w budowie (rozbiórka 4, odciąg pomocniczy podwiązany - catenary_scene.cpp ~716-845,
  `kTiedCord`, podwiązanie linką od uchwytu 4210): gdy rura (wysięg pomocniczy) jest krótsza, niż wypada miejsce podwiązania, uchwyt
  wyjeżdża w powietrze za koniec rury - trzymać uchwyt na rurze (przyciąć położenie do jej długości z zapasem), linka od tego miejsca.
- **Do zrobienia, PRIORYTET (Jan 2026-12-01 00:18: „bez tego nic nie mogę dalej sieciować”):** odciągi prętowe słupów kotwowych do ziemi.
  Źródła i karty już zebrane w MODELE.md (sekcja ★ „Kotwienie słupów do ziemi”: 33-1550 35 kN, 23-1540, 33-1560 22 kN, z izolacją 13-1570 /
  1580, górnicze 23-1590; głowice fundamentu 23-1321/1322/1331..., fundament 1411; góra 7,10 m nad fundamentem, w poziomie 8,10 m ±0,20).
  Modeli brak (w components nie ma 15xx) - na start bryły z kodu (pręty, nakrętka rzymska, obejma wg szerokości słupa a, głowica),
  podmiana na modele Jana później. Kod: odciąg przy słupie kotwowym w przedłużeniu linii kotwienia (od łańcucha), automatycznie przy
  kotwieniu + ręcznie w edytorze (wł./wył., kąt w planie, odległość, nośność 22/35 kN, z izolacją); wpis opcjonalny, stare scenerie bez zmian.
  Jan 00:19: odciągów na sieci jest pełno, połowa nie wiadomo po co - więc RĘCZNIE na dowolnym słupie (dodaj / usuń / ustaw), a przy
  kotwieniu (do swojego słupa i do istniejącego) - Z AUTOMATU, wymuszony (słup kotwowy zawsze dostaje odciąg w przedłużeniu kotwienia).
- Podstacja przy zjeździe pod prądem z izolowanego przęsła (wyjaśnione Janowi): zdrowe sekcje - nic nie wybija, łuk tylko na ślizgu;
  sekcja ze zwarciem / uszyniona - zwarcie przez pantograf, odpływ wybija, próba linii wykazuje zwarcie, dopóki lok stoi w przęśle.

## START TUTAJ – 2026-11-30 23:20 – uchwyty odległościowe przewodów jezdnych (bryła z kodu), exe NIESPRAWDZONE

- `build_geometry`: przy dwóch przewodach jezdnych i przęśle z wieszakami - `fitting_kind::spacer` (nowe pole `span_fitting::spread`):
  do 24 m bez, do 50 m jeden w środku, dłuższe dwa w 1/3 i 2/3 (Iet-107 4.6.1.8 + Głowacki rys. 7.17; Jan: „się nie gryzą”). Odcinek do
  kotwienia (bez wieszaków) bez uchwytów. `build_solid`: płaskownik w poprzek nad przewodami + dwa zaciski (bryły zastępcze, Jan zrobi
  modele). Usuwane w przerwie izolatora sekcyjnego jak uchwyty wieszaków. Test t „uchwyty odleglosciowe” OK.

## START TUTAJ – 2026-11-30 23:15 – tryb uproszczony zasilania (bez podstacji: napięcie nominalne łańcucha), exe NIESPRAWDZONE

Jan: „tryb basic low tier noob”: bez podstacji i kabiny druty mają 3 kV bez izolatorów i odłączników. Odłączniki w nim nic nie robią
(mogą stać), tor bez prądu - napięcie łańcucha 0.
- `catenary_power_scene.cpp`: `real_source` (podstacja / kabina z pliku sieci albo zasilacz wpisany w scenerię, nie dorobiony),
  `mark_basic` w `rebuild`: łańcuchy łączone (odłączniki w dowolnym stanie, łączniki, zwarte przęsła naprężenia) w grupy; grupa bez
  prawdziwego zasilacza (także przez kabel odpływu) - `State.basic`. `catenary_power_voltage`: przęsło z `basic` - `NominalVoltage`.
  Połączenie z łańcuchem podstacji - cała grupa w pełnym modelu. Dorobione zasilacze nie zasilają obwodu.
- `Traction.cpp`: przęsło nowej sieci (`m_catenary`) bez zasilacza w Powergrid - bez błędu w logu i bez dorobionego zasilacza
  (podstacje nie są w Powergrid, więc wcześniej każda dawała błąd).
- Edytor, widok „obwody”: łańcuchy uproszczone bursztynowe (#D9A441), przy 0 V szare. `catenary_power_basic(span)`.
- Log „Catenary power: …” podaje liczbę przęseł w trybie uproszczonym.

## START TUTAJ – 2026-11-30 23:00 – podstacje na mapie, zmiana nazwy, odłącznik zasilający ręcznie, bez menu starych zasilaczy (exe NIESPRAWDZONE)

- Strona Zasilanie: menu starych zasilaczy (`tractionpowersource`: „New power source”, „Power sources in the scenery”) usunięte razem
  z zapisem ich z edytora (`catenary_power_lines/saved`, blok w `editor_mode::save`). Gra czyta je jak dotąd, lista zasilaczy łańcucha
  dalej je pokazuje („stary zasilacz”), ale najpierw podstacje i kabiny z plików sieci.
- Podstacja / kabina: „Nowa …: LPM na mapie” i „Przesuń: LPM na mapie” (`power_placing/power_moving`, `power_cabin`,
  `substation_moving`), znacznik z nazwą na mapie strony 6 (kabiny niebieskie). Położenie liczy się tylko dla odpływu bez odłącznika
  (kabel do najbliższego przęsła z jej nazwą).
- Zmiana nazwy: `catenary_substation_rename` - przepisuje `power` łańcuchów i izolatorów sekcyjnych i `partner` innych podstacji;
  nazwa zajęta / pusta / ze spacją - nie. Test w te.
- Odłącznik zasilający ręcznie: przycisk „Odłącznik zasilający na tym słupie” przy wybranym podwieszeniu (od łańcucha słupa do kabla,
  zamknięty) i „Na wybranym słupie” w wierszu odpływu (od razu przypisany). `feeder_disconnector_at` w editormodecatenary.cpp.
- Strona słupów domyślnie „tylko edycja” (`pole_insert{false}`; Jan nastawiał słupów klikiem po alt-tabie).

## START TUTAJ – 2026-11-30 22:30 – wskaźniki We na wysięgnikach (karta 13-2100), w exe NIESPRAWDZONE, NIE ZACOMMITOWANE

Użytkownik: „cały zestaw wskaźników… ręcznie przez wybór słupa/wysięgnika i wybór wskaźnika”, papier z Kolprojektu. Jan chce, żeby
przed commitem i pushem pytać (mniej małych commitów).
- Karta 13-2100 (BPKiUI Łódź, `E:\SYF\INNE\PDF\Katalog ESN\z- KATALOG 4 -z.pdf`): tablica We1÷We9 w płaszczyźnie wysięgnika, dolny róg
  w obejmie 4210-2 na wysięgu pomocniczym, górny w uchwycie 4760-1 na ukośniku. Położenie wynika z odstępu rur (tablica pionowo,
  przekątna 0,762 m) - na 1110/1120 przy zasięgu 1,6 m wypada ~0,4 m od zaczepu ukośnika; 78 z 574 kart rurowych się nie mieści (log).
- Wpis podwieszenia `sign <we1|we2a|we3a|we4a-c|we8a-c|we9a-b> [<wariant tekstury>] [back]` (`suspension::sign/sign_skin/sign_back`,
  tablica `catenary::kSigns` w catenary_suspension.h: model pkp/wskazniki/<nazwa>, tekstury we8_1/_2, we9_1/_2/_3 = zużycie).
  Solver: `assembler::place_sign` (nadpisania `#sign` ±1, `#sign_height`, `#sign_model`), części sign / sign_clamp / sign_cord_clamp.
  Scena: tekstura z wariantu (`sign_skin`). Edytor: przy wybranym podwieszeniu combo „Catenary indicator”, suwak zużycia, „facing
  the other way”; zmiana karty zostawia wskaźnik (keep_lifted).
- Brak modeli: We1b/c, We2b/c, We3b/c, We9c, We10a–f, tabliczka „400”. We4b/c, We8b/c, We9b mocowane jak romb (dodatkowa tabliczka
  nad górnym rogiem - do sprawdzenia z Janem).
- Domyślne odpływy nowej podstacji / kabiny z edytora: 10, 20, 30, 40 (było 10, 20).
- Testy: tc „wskaznik We jako opcja” OK, ts „wskazniki We” OK, te „wskaznik We” x3 OK; te, tsc, tk OK. .po: 5 nowych tekstów.

## START TUTAJ – 2026-11-30 01:40 – podstacje i kabiny z odpływami (etap C/D), w exe NIESPRAWDZONE

Użytkownik 01:20: „stary wpis niech się czyta dla starych scenerii, rób nowe pod nowe”, nastawy z Głowackiego albo instrukcji PLK,
wrzucać od razu na gita (był przy komputerze dopiero następnego wieczoru).
- Nowy wpis w pliku sieci: `node -1 0 <nazwa> substation [cabin] at x y z [voltage V] [internal Ω] [recuperation]
  [outlet <nr> [disconnector <odłącznik z kablem>] [trip A] [reclose s] [repeat n] [lockout s] [partner <podstacja>.<odpływ>]]...
  endsubstation` (`catenary::substation`, parse/write, przesunięcie origin). Łańcuchy biorą nazwę podstacji jako `power`.
  Stary `tractionpowersource` dalej działa (gdy nazwy nie ma wśród podstacji nowej sieci).
- Obwód: `catenary_power::breaker` na gałęzi szyna → przyłącze; otwarty wyłącznik = gałęzi nie ma (wyspy bez niej). Wyzwolenie od
  prądu, ponowne załączenie po próbie linii (wyspa za wyłącznikiem z odłącznikiem uszynionym = zwarcie, nie załącza, liczy próbę),
  blokada, uzależnienie (`partner`, Głowacki s. 211). Prostownik podstacji bez własnego wyłącznika. Przyłącze bez odpływu – wprost
  z szyny; odpływ bez przyłącza – kabel do najbliższego przęsła. Mapowanie przęseł liczone jak przy załączonych wyłącznikach (część za
  wybitym odpływem zostaje w obwodzie, z 0 V). Stan wyłączników przenoszony przez przebudowę po nazwie.
- Nastawy: Głowacki liczb nie podaje (tylko kabina o 20 % niżej, s. 211); instrukcji PLK z nastawami w sieci nie znalazłem.
  Domyślnie odpływ podstacji 3000 A (Rojek, IK: symulacje IdPT = 3 kA, badania BWS 2500/3000 A), kabiny 2400 A; napięcie 3300 V,
  opór 0,2 Ω, ponowne załączenie 1 s, 3 próby, blokada 60 s (jak stary kod). di/dt – nie zrobione (artykuły podają stromości zwarć,
  nie nastawy).
- Edytor: strona Zasilanie, „Podstacje i kabiny sekcyjne sieci”: nowa przy kamerze, napięcie / opór / rekuperacja, przeniesienie do
  kamery, odpływy (numer, odłącznik z kablem z listy, nastawa, współpracujący, stan wyłącznika), usuwanie. Nazwy podstacji nie da
  się zmienić w edytorze (łańcuchy trzymają ją jako power).
- Testy: test_power 17 (dwa odpływy, zwarcie na torze 2, próba linii, blokada, załączenie po zdjęciu uszynienia), 18 (uzależnienie),
  test_suspension (zapis/odczyt), test_editor (dodanie/zmiana/zapis/usunięcie). build.sh na C++20.

## START TUTAJ – 2026-11-29 23:10 – odłącznik: animacja przełączania, klik w wolnej kamerze, skrzynka z wajchą (w exe NIESPRAWDZONE)

- Animacja: `scene_disconnector::shown` (−1 = stoi w stanie, inaczej pokazywany ułamek drogi 0..1), `catenary_disconnector_switch`
  zostawia stary pokazany stan i zmienia stan od razu (prąd przełącza się natychmiast), `catenary_disconnector_animate(Dt)`
  (z `state_manager::update`, po kołysaniu) przesuwa `shown` do celu w 1,5 s (`kDisconnectorTravel`) i co 0,05 s przestawia
  przęsło (`refresh_disconnector`, czyli przebudowa przęsła – drogo; lepiej kiedyś `catenary_part_place` na samych częściach).
  Edytor (`catenary_disconnector_update`) – od razu, bez animacji. Test: „odlacznik: przelaczenie od razu, animacja kolyski 1,5 s".
- Klik: części modelowe odłącznika (podstawa, kołyska, izolator 7430) są w `DisconnectorParts` (model → indeks odłącznika),
  czyszczone w `drop_span_parts`. `drivermouseinput.cpp`, FreeFly + ControlPicking, LPM: `catenary_disconnector_click` przed
  `Region->on_click`. Cykl: zwykły zamknięty↔otwarty; ze stykiem uszyniającym (0663/0664) zamknięty→otwarty→uszyniony→otwarty→
  zamknięty (`closing`). Podpowiedź w `drivermode.cpp` (`disconnector_tooltip`), także bez trybu debug: „Odłącznik X (karta): stan –
  LPM: następny" (`lang/editor_pl.po`, klucz z `{}` przez `std::vformat`).
- Skrzynka napędu: placeholder `disconnector_drive` (bryła) z wajchą 0,45 m, −40°..+40° wg pokazanego stanu; napęd silnikowy bez
  wajchy. Skrzynka i wajcha to bryły, nie modele – w nie się NIE klika (klik tylko w modele na górze słupa).
- Poza siecią (do testów w grze): Shift+F11 w edytorze (też Plik → „Jedź najbliższym pojazdem") wychodzi z edytora prosto do
  kabiny pojazdu najbliższego kamerze edytora, do 50 m (`editor_mode::drive_nearest_vehicle`, to samo szukanie co F5; wsiadanie
  przez `Global.editor_enter_vehicle` jak „Postaw i jedź").
- Połączenia z innymi łańcuchami: zmiana samego „at" (pole „m", przeciągane) idzie skrótem `connection_spans_moved` w
  `catenary_chain_update` – tylko `span_extras` przęseł tych połączeń, bez przebudowy łańcucha (wcześniej ok. 2 s na każdą zmianę).
- Widok → Sieć: „Kolory przęseł wg odcinków" (każdy odcinek łańcucha między kotwieniem / izolatorem sekcyjnym swój kolor,
  przęsło z izolatorem w dwóch kolorach) i „wg obwodu" (`catenary_power_island_near`: wyspa obwodu z zasilaczem – kolor wyspy,
  bez zasilacza szare, z odłącznikiem uszynionym ciemnoczerwone). Jedno na raz, domyślnie wyłączone. `span_painter` w
  editormodecatenary.cpp; `circuit::island_fed / island_earthed` (test w test_power.cpp). W exe NIESPRAWDZONE.
- OBWÓD PRĄDU – nowe zasady (użytkownik 2026-11-30 00:40, „izolator tylko izoluje, reszta się wyklaruje"; starego liczenia nie
  trzeba zachowywać, stara sieć z mastera tego nie używa): `span_input.chain` – końce przęseł łączą się tylko w obrębie łańcucha
  (izolator = przerwa), między łańcuchami tylko łączniki 0642/0648 (link), 0650/0652 (przęsła przy tej samej linii 3 kV łączone
  przez nią), odłączniki i zwarte przęsło naprężenia (`chains_shorted`, ten sam warunek co rysowanie 0640). Zasilacz wchodzi tylko
  w przyłączach = odłączniki z kablem zasilacza (`feed_input`, stan odłącznika), bez nich – jeden kabel do najbliższego końca
  przęsła z jego nazwą; kabina sekcyjna bez przyłączy – w każdej części jak dawniej. Nazwa zasilacza przy izolatorze zostaje tylko
  jako „czyje to przęsła" (przyłącza, kabel). Testy 15, 16 w test_power.cpp. Scena: `catenary_span_chains`,
  `catenary_chains_shorted`, `catenary_connection_links`, `catenary_disconnector_feed`. Do sprawdzenia w grze.
- Uszynienie: słup bez uchwytu („holder <słup> bare", checkbox „Bez uchwytu"; użytkownik 2026-11-30 – w przęsłach naprężenia PKP nie
  wszędzie dało mocowanie): `earthing_place_bare` – bez części, lina w tym miejscu na przęśle od poprzedniego słupu z uchwytem do
  następnego (zwis jak earthing_rope_piece), przyłącze 13-0885 do ściany słupu na wysokości liny. Na końcach sekcji ignorowane.
- Do zrobienia: model skrzynki 7460 z wajchą (wtedy klikana też skrzynka), podświetlenie pod kursorem (renderer GL 4.6), 4750,
  7420, potwierdzenie wire_in/wire_out.

## START TUTAJ – 2026-11-29 22:30 – odłącznik 7430 z modeli: kołyska i izolator napędowy (w exe NIESPRAWDZONE)

- Modele użytkownika (components): `7430-01` (podstawa, punkt `swing` – oś kołyski), `7430-kolyska` (zero na osi; `slide` / `slide_end`
  – przegub izolatora przy 0° i 34°, różnica kątów 33,97°), `7430-izolator` (zero = przegub z kołyską, `rod` 0,434 m niżej – zaczep
  drążka). Nazwy punktów inne niż w planie z 21:56 (slide/slide_end są na kołysce, nie na dole izolatora) – informacja ta sama.
- Wpis `disconnector_unit 7430 base ... swing ... cradle ... push ... push_end ... insulator ... rod ... enddisconnector_unit`
  (traction_supports.txt). Kod `disconnector_unit_parts`: podstawa w środku między zaciskami na wysokości zacisków, X wzdłuż osi
  odłącznika; kołyska obrócona 0 / pół / cały kąt wg stanu (zamknięty / otwarty / uszyniony); izolator od przegubu w dół, dół na
  pionie przez dół izolatora w pozycji zamkniętej (korbowo-wodzikowy, przy 34° przesuw 0,142 m i przechył ok. 5,5°); drążek od dołu
  izolatora pionowo do napędu (zaślepka skrzynki jak dotąd). Modele stawiane jako części przęsła (span_part) – stan zmieniony
  w edytorze przestawia je od razu. 7420 – nadal zaślepka (wpis `disconnector_unit 7420`, gdy dojdą modele).
- 22:15: 7430-01 z zaciskami `wire_in` (linka „od”, zasilanie), `wire_out` (linka „do”, strona kołyski – uszyniana), `wire_ground`
  (zacisk uszyniający). Linki do łańcuchów wpinane w zaciski (położenia z span_part, te same osie co model); z `wire_ground` przewód łukiem
  do słupa i w dół do 0,3 m nad główką (ZAŁOŻENIE – do uszynienia, jak kabel zasilacza). Przypisanie in = „od”, out = „do” wg opisu
  stanu „earthed” (strona „do” zwarta z szynami) – ZAŁOŻENIE do potwierdzenia.
- DO ZROBIENIA: konstrukcja 4750
  pod podstawą (dziś podstawa wisi na wysokości zaślepki); skrzynka 7460 z wajchą zamiast pudełka.
- Test te: „odłącznik 7430: części 3/3/3, przegub wyżej przy otwartym 0,074, przy uszynionym 0,142” OK.

## START TUTAJ – 2026-11-29 21:55 – odłączniki: karty 0661–0677 i zamocowania 0541–0546, plan modeli

- Zespoły 83-0661…0677 (tom 2, s. 17–24): wszystkie z tych samych klocków, jedno wykonanie (11): 4820-1/-2 (wsporniki na górze;
  4830 = to samo z innym mocowaniem, użytkownik: „ogarnie się z klocków LPN”), 7200-1 (izolator wsporczy, ten z LPN), 6116-1 (drążek;
  model jest, wymiar podobno zły – i tak proceduralnie), 7420-1 (odłącznik sekcyjny), 7430-1 (ze stykiem uszyniającym, 0663/0664),
  7460-1 (napęd ręczny, 0661–0667), 7470-1 (silnikowy, 0671/0672/0677 – na 0677 7460 przekreślone, ręcznie 7470), 4811-1 (tylko
  silnikowe, NIEJASNE – może łącznik drążka z napędem). Nieparzyste – prostopadle do toru, parzyste – równolegle.
- Zamocowania 23-0541/0542 (ręczny, prost./równol.), 0545/0546 (silnikowy) – tom 1 s. 157–160: poz. 1 4750 (wysięg pod zespół na
  górze), ~3 m niżej poz. 2 4770 (prowadnica drążka), ~3 m niżej poz. 3 2× 4790 (ręczny) / 4780 (silnikowy) – wsporniki napędu.
  Wykonania (0500 objaśnienia): 1 – C120–200, 4 – bramki C140–200, 5 – bramki C240 (nie w równoległym), 6 – przestrzenne 400,
  7 – dwuteowniki 180/200 na palach, 8 – 220/240 na palach, 10 – C120 na palach, 11 – C140/160, 12 – C180/200. Tabela 0541 (OCR):
  4750-6 wyk. 1,6; -1 wyk. 4; -2 wyk. 5; -3 wyk. 7; -8; -10; -11; -12 (4770/4790 jak 4750, w wyk. 7 -4). W równoległych inna
  numeracja (do sprawdzenia na karcie). 0546: „patrz Uzupełnienie nr 1: 13-0547, 13-0549” (napęd 7490?). Betonów i wirowanych w 054x nie ma.
- Użytkownik 21:46: najpierw robi skrzynkę napędu ręcznego z wajchą i same odłączniki z ruchomymi stykami i izolatorem („żeby można
  było odłączyć”). Ma też 7470, 7490 (z uzupełnienia) i 3 nieopisane skrzynki. Prośba o eksport: nóż / wajcha / izolator obrotowy jako
  submodele z originem na osi, zero = zamknięty; punkty `rod` (zaczep drążka) na odłączniku i skrzynce, `wire_N` – zaciski linek.
- **Użytkownik 21:50: odłącznik ze stykiem uszyniającym (7430) – obrót 34 stopnie.** 21:51: to jedna kołyska – jednym ruchem
  przepina z prądu (sieć) na uszynienie, nie ma osobnego noża uszyniającego; 0° = połączony z siecią, 34° = uszyniony; pośrodku
  (~17°) teoretycznie rozpięta – to stan „otwarty” (21:51).
- 21:52: izolator napędowy podąża za kołyską – pcha ją przez obrotowe złożenie (przegub). W kodzie jako dźwignia: izolator obraca się
  wokół swojego przegubu na dole tak, by jego punkt na górze trafiał w przegub na kołysce. Do eksportu: izolator napędowy jako
  submodel z originem na osi dolnego przegubu, pusty `push` na jego górze (przegub z kołyską) i pusty `push` na kołysce (to samo
  miejsce w pozycji 0°); kod liczy kąt izolatora z położenia przegubu kołyski.
  21:54: „kąt kątem, ale on się jeszcze przesunąć musi” – izolator nie tylko się przechyla, ale i przesuwa: układ korbowo-wodzikowy
  (dół izolatora prowadzony po prostej przez napęd/drążek, góra na przegubie kołyski). Kod: góra = przegub kołyski przy danym kącie,
  dół = punkt na prowadnicy w odległości długości izolatora od góry (rozwiązanie najbliższe pozycji 0°), izolator ustawiony od dołu
  do góry. 21:56: potwierdzone – drążek pcha izolator, izolator kołyskę. Użytkownik da pivot dolnego przegubu także w pozycji
  przepiętej (34°): eksport `slide` (dół izolatora przy 0°) i `slide_end` (przy 34°) – prowadnica = odcinek między nimi, skok drążka
  = jego długość; pozycja 17° liczona z kołyski. Wajcha skrzynki i drążek przesuwają się o ten sam skok.

## START TUTAJ – 2026-11-29 21:10 – LPN: nowa kolejność punktów, wpisy z generatora, krzyżowo-kotwowy jako przelot

- Użytkownik 20:55: wszystkie LPN przeeksportowane – punkty kabli po kolei 1-2-3 bez względu na wysokość (odporowe 1..3 i 4..6).
  Wpisy `lpn` generuje teraz `tests/catenary/gen_lpn.py <katalog lpn>` (flagi z nazwy: o → strain, kk → terminal, w (wysokość) → high,
  końcowe o → arrester, ramię w → swing; pivoty mount_N z osiami, gdy obrócone). 28 modeli, w tym nowe vw-p-n-03/04 i vw-p-w-01
  (mieszane: czołowe pivoty + jeden boczny – poprzecznik przesuwany w bok wg bocznego).
- Krzyżowo-kotwowy lpn-vp-k-w-01: punkty Wire_Na (1..3) i Wire_Nb (1..5) od przęseł a i b. Użytkownik: na gruncie tego nie widział –
  na razie przelot przez izolatory a (b pomijane). Do przepięcia, gdy znajdzie przykład; wtedy pewnie razem ze słupami SN.

## START TUTAJ – 2026-11-29 20:55 – LPN krańcowe kk (przepięcie na SN), lpn-hw-p-n-01 (w exe NIESPRAWDZONE)

- Użytkownik 20:36: lpn-vp-kk-n-01/02, lpn-vp-kk-w-01/02 – krańcowe do przepięcia na klasyczną SN; mocowanie i poprzecznik w jednym
  (zabudowa 18 cm, także na szersze słupy), bez innych mocowań i regulacji, jeden model w osi słupa. Wpis `lpn ... terminal`:
  zero w osi słupa (nie na czole), bez CXXX, nie na bramce (odmowa w logu). Punkty 1..3 po stronie -X (wstecz po trasie), 4..6 po +X:
  koniec sekcji – kable wchodzą od -X, początek – wychodzą od +X; w środku sekcji (ręcznie) z jednej strony na drugą, bez mostka.
  Druga strona czeka na linie SN (jeszcze nie ma).
- Zaległy lpn-hw-p-n-01 (poziomy przelot wychylny, mocowanie od boku w zerze jak hw-o) – dopisany.
- Dalej zaległy: lpn-vp-k-w-01 (krzyżowo-kotwowy, 8 punktów) – czeka na opis, jak idą kable.
- Test te „LPN kk: krańcowe na końcach sekcji w osi słupa, bez mocowań” OK.

## START TUTAJ – 2026-11-29 20:35 – przewody wzmacniające wg karty 0301: AFL70 / AFL120-wz / AFL185

- Karta 0301 (nowy 53-0301 i stary 23-0301): „Podwieszenia przewodu wzmacniającego AFL 70, 120, 185”, wyk. 5/7/9 = zaciski 5160-5/-7/-9
  = 70/120/185. Dawne AFL95/185/240 (-05/-07/-09) było z pamięci użytkownika („chuj wie skąd to wziąłem. Bierz tak jak katalog mówi”).
  Teraz: AFL70 (0301-05, kotwienie 5180-04), AFL120-wz (nazwa – AFL120 to lina uszynienia grupowego; 0301-07, 5180-07), AFL185
  (0301-09, 5180-07); średnice i masy z katalogu ELPAR, naciąg 400 daN dalej na oko. Przewody rozdzielcze L185 / 2xL185 / 3xL185 na
  0301-09 (185, ZAŁOŻENIE – wcześniej -07). Ciężar izolatora 0301 liniowo między AFL70 (0,270 kg/m) a AFL185 (0,757). Sekcje
  z „line AFL95/AFL240” w scenerii trzeba przepiąć (nieznany przewód = pierwszy z listy, czyli uszynienie AFL120).

## START TUTAJ – 2026-11-29 20:20 – linka wysięgu (4490-00) miedziana

- Użytkownik 19:46: z czego jest linka podciągająca wysięg pomocniczy. Karty: 23-1110 (z- KATALOG 3, s. 55) poz. 41 = 9811-1 w metrach
  (3,10 m, z 6301-1 ×2 i 6311-1 ×3) – rodzina 9811 to linki Cu (L16 dla -1); teowniki 23-0114 (kolprojekt1.pdf s. 64) poz. 21 =
  9812-1 „L10”, 1,60 m. Obie miedziane. 4490-00 (zastępuje 9811/9812 w rolach cord i arms_cord) bez `steel` – w kolorze przewodów
  (dane i gen_cantilevers.py; traction_cantilevers.txt wgrany na G:).

## START TUTAJ – 2026-11-29 20:05 – stan lin sekcji uszynienia / wzmacniającego / LPN (w exe NIESPRAWDZONE)

- Użytkownik 19:40: w panelu sekcji (tam, gdzie „Usuń”, granice itd.) wybór stanu drutów, nie tekstury. Wpis sekcji
  `wires new|worn|black|tarnished` (`earthing::wires`, -1 bez wpisu = dotychczasowy kolor zmatowiałego AFL). Combo „Druty” przy
  każdej sekcji (`render_earthing_wires`); nowe hasła „default##wires” i tooltip w editor_pl.po (wgrane na G:).
- Rysowanie: liny przęsła w 5 kubełkach (`catenary_solid::alu` / `attached_alu` / `scene_chain::span_alu` – std::array kAluStates):
  0 bez stanu, 1..4 = stan; kolor `catenary_alu_metal( kubełek )` = aluminiowe druty sieci w tym stanie z traction_materials.txt.
  Zmiana nagłówków catenary_span.h i catenary_suspension.h (pełna przebudowa). scenewalk.cpp (renderer gl46) rysuje 5 kubełków –
  tu tylko przeczytany, nie kompilowany (brak podmodułów).
- Test te: zapis / odczyt „wires black” w sekcji LPN OK; ts, tsc OK.

## START TUTAJ – 2026-11-29 19:45 – przewody LPN: AFL-6 35 / 70 / 120 wg katalogu ELPAR

- Użytkownik 19:37: przekroje 35, 70 i 120 („przejściowych nie będzie widać różnicy”), dane z elpar.pl/produkt/afl-6: 35 – 8,0 mm,
  138 kg/km; 70 – 11,3 mm, 270 kg/km; 120 – 15,6 mm, 503 kg/km (nowy wpis AFL6-120). Naciągi dalej na oko: 100 / 150 / 250 daN.

## START TUTAJ – 2026-11-29 19:20 – LPN: strona (od toru / obróć), kable bez krzyżowania, mostki odporowych jak na zrzucie (w exe NIESPRAWDZONE)

- Użytkownik 19:02: „guzik na drugą stronę jak dla uszynienia i domyślnie wysięgowe od toru, nie do toru”. `lpn_heading`: wychylne
  (swing) obrócone tak, by ramię (-Y modelu) szło od toru (od punktu "at" wpisu do słupa); proste jak dotąd (X wzdłuż trasy).
  `away` uchwytu = obrót o 180° wokół osi słupa (na bramce – na drugą stronę dźwigara razem z 4870-lpn). Edytor: checkbox „Obróć”
  w panelu LPN, nowy tooltip w editor_pl.po (wgrany na G:).
- Kable: `lpn_cable_pairing` – punkty słupa B dobierane do punktów A permutacją z najmniejszym odsunięciem w poprzek przęsła
  (po obróceniu poprzecznika punkty są odwrócone, kable się nie krzyżują).
- Użytkownik 19:05 (zrzut z góry): przejścia po odporowych „bez sensu”. Teraz oba przęsła kotwione w izolatorze N (behind = ahead =
  punkt N), mostek (`Place.jumper` = punkt N+n): od kabla 0,40 m przed poprzecznikiem (`kLpnJumperReach`, na oko ze zrzutu) stycznie
  łukiem do izolatora N+n, przez niego równolegle do kabli i tak samo z powrotem na kabel 0,40 m za poprzecznikiem. Dawny mostek
  łukiem 0,25 m w dół (`kLpnJumperSag`) usunięty.
- 19:15 („mostek ładny, tylko nie trafia w kable, szczególnie przy załamaniu łańcucha”): końce mostka liczone na narysowanych
  przęsłach (`earthing_rope_near` – ta sama łamana co `earthing_rope_piece`, ze zwisem) do słupa przed i za; styczne z kierunków
  tych odcinków, przez izolator N+n wzdłuż średniego kierunku obu kabli. Sprawdzone rachunkiem na załamaniu 15°.
- Test te: „LPN z mocowaniem od boku … domyślnie od toru, obrócony do toru”, boczne mocowanie vw-01 po stronie od toru – OK.

## START TUTAJ – 2026-11-29 19:05 – lpn-hw-o-n-01: mocowanie domyślne od boku (w exe NIESPRAWDZONE)

- Użytkownik 18:48: nowy lpn-hw-o-n-01 (poziomy, wychylny, odporowy, 6 punktów – pary 1-4, 2-5, 3-6 obok siebie w poprzek), pivoty
  mount_1 w 0,0 i mount_2 1,579 m niżej, oba obrócone w bok słupa. „Tam gdzie jest mount w punkcie 0,0 – od boku też mocowane
  domyślne mocowanie”: `lpn_zero_on_side` – bez CXXX na czole; zero poprzecznika w osi słupa wzdłuż kabli (nie na czole) i dosunięte
  w bok do bocznej ściany jak inne boczne (`lpn_side_shift` liczy już od zera poprzecznika w układzie słupa). Oba boczne CXXX wg
  głębokości na swojej wysokości; przesunięcie z pierwszego bocznego pivota (tu w zerze), dolny może odstawać o różnicę zbieżności.
- Test te „LPN z mocowaniem od boku w zerze …” OK.

## START TUTAJ – 2026-11-29 18:55 – C210, boczne mocowanie LPN (lpn-vw-p-n-01/02) (w exe NIESPRAWDZONE)

- Użytkownik 18:34: doszły c210 / c210-59 (beton 1701, 210 mm, ma teraz C210-59) i wychylne lpn-vw-p-n-01/02 z bocznym mocowaniem:
  pivot mount_1 (0,0866 -0,1252 -1,0967) obrócony o 90° wokół Z (oś X pivota = +Y modelu, czyli w poprzek toru, w bok słupa).
- Kod: pivot, którego oś X nie idzie wzdłuż X poprzecznika (`lpn_side_pivot`), dostaje CXXX NAJBLIŻSZE głębokości słupa na swojej
  wysokości (`lpn_mount_nearest`; 1611-11 pod czubkiem 0,213 → C210). Użytkownik 18:44: „do 5 cm pierdolić te błędy, ale próbuj
  przesuwać cały poprzecznik w bok” – `lpn_side_shift`: cały poprzecznik (z mocowaniami i punktami kabli) przesunięty wzdłuż osi X
  pierwszego bocznego pivota tak, że pivot siada na bocznej ścianie (pół głębokości od osi); w modelu pivot 0,125 od osi, na 1611-11
  przesunięcie 18,5 mm. Powyżej 5 cm – uwaga w logu (`note`).
- Test te: „LPN boczne: c210, od osi słupa w poprzek 0,1067, zero przesunięte w bok 0,0185” – OK.

## START TUTAJ – 2026-11-29 18:40 – mocowania poprzeczników LPN: CXXX, CXXX-59, 4870-lpn na bramce (w exe NIESPRAWDZONE)

- Użytkownik (2026-11-29 18:05): modele w models\siec_trakcyjna\lpn – `cXXX` (pojedyncze) i `cXXX-59` (rozstawione uchwyty), XXX =
  grubość ceownika słupa 120–240 co 20; `4870-lpn` – dedykowane mocowanie na dźwigar bramki. Zasady: proste (ramię p) – CXXX-59 w 0,0
  poprzecznika; wychylne (ramię w) – pojedyncze CXXX w 0,0 i w każdym pivocie mount_N; na bramce tylko proste, 4870-lpn w 0,0
  poprzecznika, jego punkt (w modelu nazwany `mount`, nie `mount_1`) = góra dźwigara. CXXX wszędzie, gdzie wymiar się zgadza (161x,
  betony, dwuteowniki, na razie też strunobetony – tam docelowo opaski dedykowane).
- Dane (traction_supports.txt): wpis `lpn_mount <nazwa> model <ścieżka> width <m> [spread] | gantry <x y z> endlpn_mount` (14 × CXXX,
  4870-lpn z mount -0.11 0 -0.885); w `lpn` nowe `swing` i `mount <x y z> [axes <9>]` (pivoty; osie wierszami jak w t3d, oś X pivota =
  kierunek do słupa – dziś wszystkie bez obrotu). Dopisane wychylne lpn-vw-p-n-05…08 (przeloty, punkty z modeli). lpn-vp-k-w-01
  (krzyżowo-kotwowy, 8 punktów) – jeszcze bez wpisu, bo nie ma logiki kotwowych.
- Kod (catenary_scene.cpp): `lpn_pole_mounts` – mocowanie wg grubości słupa wzdłuż kabli (width, bez niej głębokość na tej wysokości;
  `lpn_mount_for`, ±5 mm), brak pasującego → poprzecznik bez mocowania, uwaga w logu (`earthing_place::note`, też w tekście uchwytu
  w edytorze po „!”). `lpn_gantry_place` – na zwisie / nodze bramki: miejsce wzdłuż dźwigara jak 6840 (shift, domyślnie 1 m od skraju
  przy poprzednim słupie), góra dźwigara = zero zwisu + gantry_top (0,90, jak 6840), Y poprzecznika wzdłuż dźwigara, X w poprzek w
  stronę trasy; suwak wysokości na bramce nie działa. Wychylny na bramce – odmowa do logu. Części z polem `model` stawiane z tej ścieżki.
- 1701 (beton, 210 mm) – C210 od 18:55; dwuteowniki 1665–1667 (200) biorą C200.
- Testy: te „LPN: … mocowania C120-59 / C120 w zerze i pivotach” i nowy „LPN na bramce …” OK; te, tsc, tc, tk OK.

## START TUTAJ – 2026-11-28 23:45 – bryły przęseł oświetlane materiałem, AFL aluminium, koniec gołej "siec" (w exe NIESPRAWDZONE)

- Bryły przęsła (przewody, osprzęt zastępczy, linki 9811, liny stalowe, nowy kubełek `alu`) rysowane materiałem oświetlanym zamiast
  płaskiego koloru shadera line: `catenary_solid_material()` = textures/siec_trakcyjna/przewody.mat (na G:, md5
  bb8df0fec893576ab9a2391bbfe35ab2: `shader: colored`, specular 0.6, reflection 0.1, glossiness 30), bez pliku – wbudowany
  "colored". Kolor metalu (catenary_span_metal / rope / alu) idzie jako diffuse oświetlenia. Cienie, pick i DebugTractionFlag – po
  staremu płasko. ZAŁOŻENIE: wartości .mat do dostrojenia na oko w exe.
- `catenary_solid::alu` / `attached_alu`, `catenary_span_attach(..., Alu, Lines)`: liny uszynienia, przewodów wzmacniających i kable LPN
  (`earthing_rope`) w `scene_chain::span_alu`, kolor `catenary_alu_metal()` {0.62, 0.63, 0.64}.
- Gołej `siec_trakcyjna/siec` nie ma (siec.mat bez obrazka – 6120 świecił na różowo): `fitting_default()` zawsze siec_new,
  `fitting_skin()` czyta starą "siec" jako siec_new; listy tekstur w edytorze jej nie pokazują.
- Uszynienie: tekstura części na słupie – `holder_skin <tekstura>` w uchwycie (combo "Skin##holder" w panelu słupa), inaczej `skin`
  sekcji, inaczej tekstura wysięgnika na tym słupie (Jan: „ma brać z tej, co jest na słupie”).
- Mocowania LPN – ustalone z Janem 2026-11-29 00:50 (modele jeszcze nie gotowe, kod nie ruszony). Na LPN mówimy też „poprzecznik”:
  - gotowe mocowania: model z zerem w 0,0 poprzecznika, na ustalone szerokości słupa, w dwóch rozstawach na wysokość; rozstaw ściśle
    z typu poprzecznika (pole we wpisie `lpn`, bez wyboru w edytorze);
  - pozostałe słupy: pojedyncze mocowania (tył ze śrubami, jeden model) stawiane w pivotach modelu poprzecznika, przesuwane na
    szerokość słupa; przód zawsze stały (w poprzeczniku);
  - druga oś (od boku słupa): też pojedyncze tyły; kierunek z obrotu pivota – oś X pivota = kierunek jazdy mocowania do słupa, bez
    obrotu od toru, 90° od boku. Obrót czytany TYLKO z pivotów mocowań LPN (po nazwie), reszta pivotów bez zmian;
  - do ustalenia: nazwy plików gotowych mocowań, lista szerokości i wymiar słupa do doboru (szerokość u góry / głębokość na
    wysokości poprzecznika), nazwy pivotów mocowań.
- Następnie (Jan): uzdatnianie modeli odłączników.

## START TUTAJ – 2026-11-29 00:20 – linki proceduralne 4490, zerwane kotwienia wyprostowane (w exe NIESPRAWDZONE)

- Linki: część katalogu z `solid <promień>` + nowe `steel` – bryła proceduralna dołączona do przęsła w kolorze stali (kubełek liny
  kotwienia), bez `steel` – w kolorze przewodów; z daleka każda linka to odcinek w liniach przęsła (`attached_lines`,
  `catenary_span_attach(..., Lines)` przelicza linie, gdy się zmieniły). 4490-00 `solid 0.0020 steel`, 9832-02 `solid 0.0050 steel`,
  9814-03 (KB35, brąz – ZAŁOŻENIE kolor przewodów) `solid 0.00375`. Podwieszenie poza łańcuchem – dalej modele. G: traction_cantilevers
  md5 6f06ed483ca19ff21275707441d1451c.
- Zerwane kotwienia (zrzut użytkownika 22:59: „>” odstające od słupa): to było zabezpieczenie 4600 złożone pod kątem jak przy
  naciągu. `tensioner_input::slack` (całe, ucięte, w budowie; środkowe – została / ucięta): rolka ruchoma odjeżdża, aż ramiona 4600
  wyprostowane (b = oś stałej + 2·ramię, szeregowe: + drążek i małe rozstawy), urządzenie wisi w jednej linii. Kąt zwisu kotwienia
  80–85° od poziomu (losowo, sól 12) zamiast 90; środkowe zostały 75–80 (lina jeszcze ciągnie). Test te: próg końca liny 1,5 m.

## START TUTAJ – 2026-11-28 23:55 – paczka wydania bez punktów w modelach

- Użytkownik: na wydanie modele sieci mają iść BEZ pustych submodeli-punktów (wire_N, end, eye, hook, top…) – exe ich nie czyta
  (punkty są w traction_*.txt), a każdy pusty obiekt kosztuje CPU w każdej klatce (koledzy), przy tysiącach klocków na dużej stacji
  to się sumuje. Usuwa je Claude przy pakowaniu wydania: `tests/catenary/wydanie_bez_punktow.py <wejście> <wyjście>` (kopia,
  wejście nietknięte; usuwa submodel z NumVerts 0, bez animacji, niebędący rodzicem). Wersja robocza zostaje z punktami (z nich
  generujemy dane). Usuwać PRZED konwersją do e3d. Próba na 41 modelach: 72 punkty usunięte, siatki nietknięte.

## START TUTAJ – 2026-11-28 23:30 – LPN, etap 1–3 (w exe NIESPRAWDZONE)

- Użytkownik: pierwsza partia LPN w models\siec_trakcyjna\lpn (12 modeli lpn-vp-{p,o}-{n,no,w,wo}-01, przeloty też -02), mocowania na
  sztywno w modelach. Nazewnictwo (zaproponowane i przyjęte): lpn-<układ v/h><ramię p/w>-<funkcja p przelot / o odporowy / k
  krzyżowy-kotwowy>-<wysokość n/w>[o odgromnik]-<nr>. Ułożenie jak kotwienia: zero na czubku słupa w osi, X wzdłuż kabli, Z w górę.
  Odporowe: pary punktów (1,4), (2,5), (3,6) – jak na zdjęciu użytkownika (mostek między izolatorami). Zero zawsze na czubku słupa,
  regulacja suwakiem (poziome czasem siadają niżej). Punkty mają nazwy Wire_N (wielka litera).
- Zrobione jako rodzaj przewodu w sekcjach uszynienia (trasa po łańcuchach, odświeżanie, zapis, zakładka – bez zmian): wpisy
  `lpn <nazwa> model <ścieżka> through|strain [high] [arrester] wire ... endlpn` (traction_supports.txt, wygenerowane z punktów modeli),
  przewody `earthing_line AFL6-35 / AFL6-70 lpn ... lpn_through <model> lpn_strain <model>` (ZAŁOŻENIA: średnice, masy z tablic,
  naciągi 100 / 150 daN na oko). Słup: `lpn_place_at` – model na czubku (pole->top + raise), odporowy na końcach sekcji, przelot
  w środku, `lpn_model` uchwytu nadpisuje; tekstura lpn_<zużycie> (siec_X -> lpn_X, sama siec -> lpn_used). Kable: `lpn_span` – kabel N
  z „ahead” słupa A do „behind” słupa B, zwis z naciągu; mostek odporowego w środku sekcji łukiem 0,25 m w dół (na oko).
- Edytor: w zakładce uszynienia przewód „LPN 3 x AFL-6 35/70” (opis), sekcje bez kotwień; na słupie combo modelu LPN (domyślny / każdy
  z danych) i suwak wysokości −2…+0,5 m (`render_lpn_holder`). Bramki – jeszcze nie (komunikat). Furtka na słupy SN: sekcja może być
  listą słupów („poles”), a LPN szuka słupa po nazwie wpisu – słupy SN dojdą jako wpisy z typem słupa.
- Test te: „LPN: sekcja z line AFL6-35 …” OK; te, tsc, tc, tk OK. G: traction_supports.txt md5 b3fd9a68096501ec864c8cb8497d534c,
  editor_pl.po eb32341d7abd773348c6fd942397ab3b.

## START TUTAJ – 2026-11-28 22:40 – wysięgnik „w budowie”: odciąg pomocniczy podwiązany linką (w exe NIESPRAWDZONE)

- Użytkownik (zrzut z exe): ucho odciągu pomocniczego nie trafiało w uchwyt 4050 na ukośniku, a odciąg wbijał się w uchwyt liny.
  Przyczyny: `construct` przesuwał wszystko o 6 cm pod ukośnik (także ucho) i obracał odciąg równolegle do ukośnika (celował
  w miejsce liny nośnej).
- Teraz (`tie_steady` w catenary_scene.cpp): odciąg zostaje na swoim uchu (zaczep: steady_head albo zero steady), linka ta sama co
  zwykle (cord, cord_2 przy V) do tego samego końca (dolne mocowanie uchwytu liny / uchwyt linki), skrócona do `kTiedCord` 0,06 m;
  naddatek (`cord_slack`, `cord_2_slack`) wisi pionowo z miejsca podwiązania, 4 cm obok wzdłuż toru. Odciąg jest dłuższy niż
  odległość ucha od uchwytu liny (1124: 3,2 m vs 2,56 m), więc przy stałym 4210 się nie da – 4210 zsunięty po rurze pod mocowanie,
  odciąg przechodzi 6 cm pod nim (ZAŁOŻENIE: tak podwiązują – do oceny przez użytkownika).
- 22:50 (użytkownik 22:18): uchwyt liny bez liny wisi na uchu, ciągnięty linką – ucho („hook” 4140), mocowanie („end”) i linka
  w jednej prostej, jak „hang” solvera; uchwyt i odciąg dochodzone na zmianę (8 przybliżeń). Linki w V: zostaje jedna (cord_2
  usunięta), do punktu „end” uchwytu liny. Teowniki z linką do uchwytu na ukośniku (111, 120, 192 …) – uchwyt liny bez zmian.
- Złożenia bez 4210 na odciągu (140, 172, 180, 1061 …) – po staremu (linki zdjęte, równolegle pod ukośnikiem; bez łapek – nic).
  Wcześniej karty bez łapek (120, 160, 1022) w ogóle nie były podwiązywane – teraz są.
- Test te: przypadek „w budowie” przerobiony (ucho na miejscu, linka < 0,10, ten sam koniec, podciągnięty, naddatek). te, tsc OK.

## START TUTAJ – 2026-11-28 22:05 – zamienniki izolatorów na teownikach (w exe NIESPRAWDZONE)

- Użytkownik: na teownikach brakowało nowych izolatorów wymiennych. Lista podmian przepisana na grupy (`insulator_family` /
  `insulator_fitting` w editormodecatenary.cpp): teownik 7010/7110 → 7010-01, 7110-01, 7010-cro, 7610-01; 7020/7120 → 7020-01,
  7120-01, 7020-cro, 7620-01 (bez 7100 i bez -25 na teownikach – jak 2026-11-06). Rurowe bez zmian.
- Zestaw „cro” na całym teowniku dalej zostawia 7110/7120 ceramiczne (brak 7110-cro / 7120-cro) – do decyzji użytkownika, czy
  zestaw ma tam brać 7010-cro / 7020-cro.
- G: lang\editor_pl.po md5 5b83592c45729fb6a4e0c4147b21e017.

## START TUTAJ – 2026-11-28 21:40 – zaciski 5180-04/-07/-10, wire_4 (w exe NIESPRAWDZONE)

- Użytkownik wyeksportował 5180-04, 5180-07 (od nowa) i 5180-10. Punkty wire_1..3 bez zmian, nowy wire_4 (koniec liny za zaciskiem,
  0,01294 / -0,18442) – dopisany jako czwarty punkt `guide` we wszystkich przewodach (linka końca idzie dalej w dół).
- traction_supports.txt: AFL95 → 5180-04 (karta 23-0419: AFL50-95), AFL185 i AFL120 (uszynienie) → 5180-07, AFL240 → 5180-10
  (ZAŁOŻENIE wg numeracji – do potwierdzenia), L185 Cu (rozdzielczy) bez zmian na 5180-07. Długość do wire_1 ta sama (0,14724).
- Test te: oczekiwanie przewodu wzmacniającego AFL95 zmienione na 5180-04; te, tsc OK.
- G: data\traction_supports.txt md5 3109771606572397eb01145f854b4389, models\siec_trakcyjna\MODELE_DO_ZROBIENIA.txt zaktualizowany.
- Wpis o wysięgniku z Radomia w SKLADANIE_RECZNE.md (uchwyt liny na ukośniku dolnym + wysięg pomocniczy wprost do słupa).

## START TUTAJ – 2026-11-28 20:55 – izolatory z tworzywa (-cro) i żywiczne 7600–7630 (w exe NIESPRAWDZONE)

- Użytkownik: nowe izolatory prosto z Blendera, tekstury wymienne jak reszta, baza `izolatory_1` (new/used/old/extreme, mat-y
  i normals/ na G: zgodne z konwencją uszynienia). Modele (G: components, sprawdzone): `7010-cro`, `7020-cro`, `7100-cro`
  (punkt `end` 320/320/330 mm – jak -01), `7040-cro` (`eye` 390 mm), `7600-01` (`end` 230), `7610-01` (`end` 247,5),
  `7620-01` (`eye` 230,9), `7630-01` (`eye` 251); wszystkie mapa -1, LOD0–5, punkt na wierzchu. „cro” = odpowiedniki
  z tworzywa z `Chorwacja.pdf` (zamiast planowanego wcześniej -02).
- Kod: część katalogu wysięgników ma nowe klucze `skin <nazwa>` / `skin_default <nazwa>` (jak 6130/7310: „siec” w teksturze
  wysięgnika zamienione na nazwę, dopisek zużycia zostaje; przy samej „siec” – skin_default). Wszystkie 8 części: `skin izolatory_1
  skin_default izolatory_1_used`. Zestaw „cro” pojawia się sam w combo „Izolatory” (etykieta „z tworzywa”), ręczna podmiana
  rurowych 7100/7010/7020 ma teraz -01 / -02 / -cro / -25. Teowniki w zestawie cro zostają ceramiczne (log, jak przy 25).
- Użytkownik 20:47/20:48: 7600 / 7610 / 7620 to żywiczne odpowiedniki 7100 / 7010 / 7020 (krótsze) – dodane do ręcznej podmiany
  izolatora rurowego (`kResinInsulators` w editormodecatenary.cpp; z żywicznego da się wrócić na resztę wykonań). 7040-cro to
  izolator podwieszeniowy – „jak się przyda”, na razie nigdzie. 7630 to żywiczny odpowiednik 7030 (podwieszeniowy na dwa rodzaje
  mocowań, NIE 7040); 7030 jeszcze nie ma żadnego – gdy dojdzie, dopisać parę 7030 ↔ 7630.
- Testy: tsc „izolatory z tworzywa (cro)” OK, te (zestawy 25 i cro) OK, tc, tk OK. Uwaga: tsc/te trzeba uruchamiać z katalogiem
  danych jako argumentem (`tests/catenary/tsc tests/catenary/data/`), bez niego wywalają się na argv[1]; build.sh ma -std=c++17,
  a kod już wymaga C++20 (std::ranges) – budowałem z -std=c++20.
- G: data\traction_cantilevers.txt md5 6d957f28a6b412985ad81ae298995fd4, lang\editor_pl.po md5 98044988398c1c94a098f265079c07d9.

## START TUTAJ – 2026-11-25 01:40 – rozbiórka kotwień: zwisanie z przegubu, stos na dole prowadnicy, tekstury (w exe NIESPRAWDZONE)

- Jan (01:20, po pierwszym teście): ucha liny (kausze) przy pręcie i na końcu martwym nie rysować; urządzenie z dźwignią i
  izolatorami ma zwisać w dół, nie stać jak przy naciągniętych drutach - wybrał „z przegubu przy słupie”.
  Solver zapisuje przeguby (`tensioner_result::hinges`): ciężarowe "*" w 4450 (otwory uchwytów), stałe "messenger"/"contact"
  w punkcie startu łańcucha; rozdzielone z przedrostkiem "contact_device.". `anchor_hang` obraca części grupy (ciężarowe: wszystko
  poza bracket_*, stosem, prowadnicą, old_ring/old_rod), końce drutów i linę urządzenia (bez ostatniego punktu - przy stosie),
  tak że kierunek przegub→końce drutów idzie w dół pod kątem (90 kotwienia; środkowe 75-80 losowo, Jan 01:25). Stany: całe, ucięte,
  w budowie; środkowe: lina została / ucięta. Końcówki drutów pionowo. Lina na rozebranej bez uch i przekładki.
- Jan 01:26: stos opiera się o najniższe położenie na prowadnicy, nie o ziemię - „to samo przy normalnych kotwieniach”. Solver:
  `lowest` = max(ground, guide_bottom − wysokość pierścienia nad spodem stosu) przy prowadnicy rurowej na uchwytach (bez niej i przy
  starej 0454 - grunt); dla 0461: −0,20. Nowa uwaga "the weights rest on the bottom of the guide". `dismantled_weights guide` zsuwa do
  `lowest`.
- Jan 01:28: `dismantled_weights scrapped` - rozsypane, a stal na złom: zostają ciężary i uchwyty do słupa, bez liny i drutów.
- Jan 01:23: przycisk „Ciężary na grunt” (rozsypane): `ground` kotwienia z `editor_mode::ground_at` pod stosem względem główki
  (jedna wysokość dla wszystkich ciężarów). Lina kotwienia środkowego leży dalej na 0,50 pod główką (bez gruntu scenerii) - DO ZROBIENIA.
- Jan 01:25: tekstury wymienne - kotwienie: combo „Tekstura kotwienia” (wpis `skin` już był), środkowe: nowy wpis łańcucha
  `middle_skin` + combo. Lista siec_trakcyjna/siec* z .mat.
- Jan 01:34 (zrzut: rozsypane „akceptowalnie”): osobna wysokość pod każdym ciężarem odrzucona (przesada); dodany wpis
  `dismantled_lift <m>` (±1, Jan 01:44: też na peron - model t3d edytor nie bierze za grunt) i suwak „Ciężary wyżej / niżej (m)” - rozsypane (i pręt, koniec liny) wyżej/niżej o tyle.
- Testy: te OK; tt ma 2 BLAD także bez tych zmian (wczytanie traction_tensioners.txt, 0461 - argument/dane testu, nie ruszane).

## START TUTAJ – 2026-11-24 22:30 – kotwienia rozebranej sieci (w exe NIESPRAWDZONE)

- Jan (24.11): co zostaje z kotwienia łańcucha rozebranego. Wpis kotwienia `dismantled intact|cut|looted|gone|construction`
  (`anchor::dismantled`, bez wpisu -1 = wg łańcucha) i `dismantled_weights guide|scattered`. Działa tylko, gdy łańcuch z tym
  kotwieniem ma `dismantled` > 0 (`anchor_chain_dismantled`, najdalszy stan łańcuchów kotwienia).
- Wg łańcucha (decyzja Jana): wires → całe albo ucięte LOSOWO (`dismantle_random`, klucz = nazwa + położenie słupa, sól 6),
  looted → rozkradzione, poles → nic, construction → w budowie.
- Całe: urządzenie jak zwykle (ciężary wiszą - ZAŁOŻENIE: łapie je zabezpieczenie 4600), końcówki lin i przewodów 0,25–0,70 m za
  uchwytami krańcowymi, opadające (bryły w `Anchor.rope`, rysuje je przęsło-nosiciel do kotwienia; promienie z traction_<typ>.txt).
- Ucięte: końcówki jak wyżej, stos na ziemi (`fallen_stack`): `guide` (domyślnie) - ciężary, pręt, łączniki i pierścień zsunięte
  w pionie tak, że spód pręta = `ground` wpisu; `scattered` - ciężary i pierścień płasko po spirali wokół osi stosu (obrót i
  przechył losowe), pręt i łączniki leżą obok; koniec liny urządzenia schodzi za stosem (na ziemię). ZAŁOŻENIE: rolki, dźwignia
  i zabezpieczenie zostają, gdzie były - do oceny w exe.
- Rozkradzione (Jan): tylko to, co przykręcone wprost do słupa = role `bracket_*` (z `.back`), bez liny. Nic: nic (słup własny
  kotwienia zostaje, chyba że łańcuch ma `poles`). W budowie (Jan: „bez ciężarów”): bez ciężarów, pręta, łączników, pierścienia
  i wszystkiego po stronie drutów (role messenger*/contact*/equalizer); lina urządzenia skrócona do 0,5 m za ostatnią rolką (ZAŁOŻENIE).
- Edytor: panel kotwienia, gdy łańcuch rozebrany - „Z kotwienia zostało” + „Spadnięte ciężary” (przy uciętym, nie przy stałym).
  lang/editor_pl.po: nowe hasła na końcu - wgrać na G:.
- Test te: „rozbiorka: kotwienie cale / uciete / ...” OK (67 części całe, 10 rozkradzione, 26 w budowie).
- 22:30 kotwienie środkowe (Jan: „tak jak mówisz, ale z opcją wyboru”): wpis łańcucha `middle_dismantled intact|cut|looted|gone|
  construction` (`chain::middle_dismantled`, -1 wg łańcucha jak kotwienia, klucz losowania `<łańcuch>/<middle>`). `assemble_middle`:
  urządzenia na sąsiednich słupach zostają (looted/construction - `anchor_strip`, wychodzi to samo: same uchwyty), bez V, zacisków
  i obejmy 4160; lina (`middle_wreck_rope`): intact - pionowo z urządzenia do gruntu (0,50 pod główką słupa sąsiada, ZAŁOŻENIE), łuk
  i dalej po ziemi w stronę słupa środkowego (długość do zacisku minus spadek, lekkie fale); cut - końcówka 0,25–0,70 m pionowo.
  Edytor: „Z kotwienia środkowego zostało” w sekcji kotwienia środkowego, gdy łańcuch rozebrany. Test te OK.
- Odciągi sieci na rozebranej linii - NIEZROBIONE, Jan chce najpierw ogarnąć odciągi (kod z 01.11 jest, w exe niesprawdzony,
  brak modeli 6303-7, 5270-3, 6301-3).

## START TUTAJ – 2026-11-22 17:15 – izolator sekcyjny: lina z Y sąsiada, Y wyłączane przy izolatorze (w exe NIESPRAWDZONE)

- Użytkownik: w YC120-2C150 góra izolatora sekcyjnego mija linę nośną. Przyczyna: kształt liny w sieciach z Y zależy od sąsiada
  (`solve_joined` / `join_y` przez hvNext), a części izolatora stawiane były zaraz po utworzeniu przęsła – przy wczytaniu przed
  InitTraction (bez połączeń), w edytorze przed utworzeniem następnego przęsła. Test na prawdziwych przęsłach: 4 m od podwieszenia
  lina bez sąsiada 5 cm wyżej. Teraz: `rebuild_span_only` = `make_span` + `span_extras`; `rebuild_chain` najpierw wszystkie przęsła,
  potem części; przed Initialized części z kształtu liny (izolatory, łączniki) nie są stawiane – stawia je `refit_span_parts`
  w pierwszym `catenary_scene_resolve` (po InitTraction) dla przęseł z `span_fitted_parts`.
- Użytkownik: izolator sekcyjny bliżej wysięgnika niż sięga Y – Y przy tym podwieszeniu ma nie być („tak jest na gruncie”).
  `y_at` (catenary_span.cpp): przerwa (gap przewodów albo liny) w tym przęśle albo w sąsiednim bliżej podwieszenia niż 0,5·Ly →
  bez Y po obu stronach podwieszenia (Y to jedna linka na dwa przęsła). Dotyczy też izolatorów przęsła izolowanego (też „gap”).
  Test tymczasowy: izolator 4,5 m od podwieszenia w YC120-2C150 – Y znika, w środku przęsła – zostaje.

## START TUTAJ – 2026-11-22 16:40 – łącznik 0640 przepisany (w exe NIESPRAWDZONE)

- Użytkownik: łączniki w zwartych przęsłach naprężenia nie trafiały w druty, nie zależały od liczby przewodów, czasem zacisk w osi
  słupa (przy mocowaniach). Przyczyny: przewód/lina liczone prostą między punktami przęsła, jedno „S” do jednego przewodu, a lina
  drugiego łańcucha rzutowana na JEGO wspólne przęsło z przycięciem do końców (poza nim -> koniec przęsła = oś słupa).
- Teraz (`overlap_connector`): liny i przewody obu łańcuchów z `catenary_span_point` (górna/dolna lina, każdy przewód), przęsło
  drugiego łańcucha szukane po miejscu (każde jego przęsło, które obejmuje punkt). Kształt wg karty 33-0640 (katalog 2 s. 5):
  3/4/26/30 lina A–łuk–lina B–„S” do obu przewodów B (6601-1, mały łuk między nimi); 10 przewód A–lina A–łuk–lina B–przewód B;
  20 łącznik 9861-1 + po 3 linki na linę z każdej strony, 2 z nich do przewodów (6601-2); 32/35 łącznik 9861-1, łuk przez obie
  liny obu łańcuchów, „S” do przewodów jednego. Kody bez karty (0, 1, 2, 5, 11, 14, 36, 37) wg budowy: 1 przewód jak 10, 2 liny
  jak 32, inaczej jak 3 – ZAŁOŻENIE, do potwierdzenia. „S” schodzi do łańcucha z niższym przewodem (pracujący) – ZAŁOŻENIE.
  Nowa funkcja `catenary_span_code` (catenary_span.h). Na karcie „przy każdym słupie krzyżowym” tylko dla 3/4/26/30/32/35 –
  dla 10 i 20 też przy każdym (jak dotąd) – do potwierdzenia.
- Przęsło izolowane: izolatory 7150 w linie i przewodach do kotwienia, domyślnie 2 m od słupa krzyżowego (karta 0060 „izolacja”
  przy K1, odległość na oko); łączników brak. 16:45: przesuwane jak izolator sekcyjny – wpis `isolated start|end [at <m>]`
  (`chain::isolated_at`, ujemne = 2 m), w przęśle co najmniej 0,5 m od końców; w panelu przęsła naprężenia przy „przęsło
  izolowane” suwak dla każdego z dwóch łańcuchów + przycisk „2 m”. Test ts (zapis/odczyt) OK.
- G: lang\editor_pl.po: dopisane na końcu 1395 haseł z repo, których tam brakowało (nic istniejącego nie zmienione; 185 haseł
  tylko z G: i 10 różnych tłumaczeń zostało jak było). md5 po zapisie w logu sesji.

## START TUTAJ – 2026-11-22 14:50 – odgromnik 7310 wg katalogu 2 (grupy 0600 i 0800)

- Karty w „z- KATALOG 2 -z.pdf” (s. 25–27 pdf): **0681 → 7310-1 słupy ceownikowe** (szkic przekroju: słup z ceowników jak 161x),
  **0683 → 7310-4 dźwigary bramek**, **0684 → 7310-3 słupy dwuteownikowe** (belka + tylna płytka na 4 śrubach wokół dwuteownika
  = nasz regulowany tył 7310-00). Betonów (1701/1711) ani wirowanych w katalogu nie ma – -03 na 1701 to decyzja użytkownika.
- Wykonania 5–8 kart = przekrój liny nośnej (L70/95/120/150) → uchwyt równoległy 5560-5 / 5500-6 / 5570-6 / 5550-5 (model brak);
  linka 9812-6 4,00 m. Nie zależą od słupa.
- Grupa 0800 odgromnika nie ma (uszynienia, zwierniki 7360/7370 – karty 0891–0897 pokazują ten sam wzór: jedno urządzenie,
  zamocowanie wg profilu słupa obejmami 6810/6820).
- Zrobione: `arrester 7310-03` dopisany do 1665/1666/1667 (dwuteowniki; użytkownik 2026-11-22: „7310-03 idzie też na słupy
  dwuteo”). G: data\traction_supports.txt md5 b5f6650ec9fbb990199e5f0546ae685f.
- Ustalone (użytkownik 15:31/15:51): 161x dostają 7310 wg ceownika – **-01 C120, -05 C140, -06 C160, -07 C180, -08 C200, -09 C220**
  (inne rozstawy i regulacje śrub). Modele -05..-09 są na G: (components), punkty linek we wszystkich te same co w -01
  (użytkownik 15:59) – wpisy `arrester 7310-05..09` gotowe. 16 słupów 161x ma klucz arrester wg komentarza `// C...`. -03 na betony wg starego Kolprojektu;
  na wirowane nic (nie widział tam odgromnika). Test te: „wszystko OK”.

## START TUTAJ – 2026-11-22 – NA POCZĄTKU PRZYPOMNIEĆ JANOWI (prosił 22.11 00:05)

1. **Uszynienie na 1701 (i 1711):** wpis `pole 1701` w traction_supports.txt nie ma `earthing` (uchwyt 6120) ani `earthing_arm` (6130),
   więc lina uszynienia nie ma się czego złapać ("pole 1701 carries no earthing holder (6120)") i rwie się na betonach – to
   prawdopodobnie ta "droga przez bramki", której nie widzi. Na 161x działa (końce, mocowania, linki do słupów). Zapytać Jana:
   które wykonanie 6120 na beton (osobne w karcie 0805? tył regulowany jak 7310-00?), na jakim mocowaniu 6130 na 1701 (płaskownik ze
   śrubami jak 7310-03/-00?) – nazwy modeli. Dopisać do 1701, dodać wpis 1711 (= 1701), wgrać na G:.
2. Jeśli dalej "no way along the chains" przez bramki – poprosić o linie `Catenary: earthing` z logu, nazwy zwisów i plik sieci z G:.
3. Linki odgromnika teraz sztywne (stiff_cable, Bézier: z uchwytu wzdłuż liny w stronę słupa, w przyłącze w kierunku wire->wire_end,
   zwis ≤0,15 m) – commit 56a60cf, wszystko-gl46 83cb75d – czeka na test w exe. Jan wcześniej uruchomił STARE exe (nie znało
   `back_turn` -> 7310-03 odrzucony -> brak odgromnika); po przebudowie OK.
4. Uwaga: te (test_editor) segfaultuje z `./` także przed zmianą 56a60cf; tsc ma 7× BLAD też przed – nie ruszone, sprawdzić.

## START TUTAJ – 2026-11-21 noc – poprawki odgromnika po pierwszym teście

- Użytkownik 21:38: odgromnik bez tekstury i „obrócony o 90°”, linka w dobrym miejscu; 7310-01 na 161x w ogóle nie leży.
  Zrobione: tekstura - zamiast "none" tekstura osprzętu (siec*), a z kluczem `skin` / `skin_default` wpisu `arrester` jak przy 6130
  (DO USTALENIA, na jakiej teksturze są modele 7310); klucz `turn <stopnie>` wpisu `arrester` - obrót modelu wokół pionu (punkt
  wire bez obrotu) - DO USTALENIA kierunek (+90 / −90), na razie 0; 161x bez odgromnika (klucz słupa usunięty), zostaje 1701.
- 21:46: obrót OK (turn 0), tekstura `siec` (osprzęt) - OK. Linka nie trafiała: modele 7310-01/03/04 mają punkty wire_1, wire_1_end,
  wire_2, wire_2_end (współrzędne t3d = układ części, jak 6130 `wire`). Użytkownik: wire_2 → lina nośna, wire_1 → lina uszynienia,
  gdy słup jest w sekcji uszynienia (bez uszynienia schodzi do ziemi przy słupie - na razie nic). Dane: `wire` / `wire_end` (wire_2)
  i `earth` / `earth_end` (wire_1); linka wychodzi z przyłącza prosto do punktu _end, dalej łukiem. Linkę do uszynienia rysuje
  przęsło z liną uszynienia (earthing_rope, `Suspension.arrester_earth`), 0,3 m od uchwytu liny w stronę następnego słupa; nie do
  przewodu wzmacniającego. 7310-04: wire_2 (0,64574; 0,02157; 0,4054), wire_1 (0,24166; 0,02157; 0,4054) - do bramek.
- 22:00: kierunek linek odwrotnie - od liny łukiem do wire_2, dalej prosto do wire_2_end (tak samo uszynienie: lina → wire_1 →
  wire_1_end); tył 7310-00 na 1701 obrócony o 180° - klucz `back_turn 180` wpisu arrester (obraca tylko tył).

## START TUTAJ – 2026-11-21 noc – odłączniki bez modeli (etap E, część obwodowa)

**W exe NIESPRAWDZONE** (testy tp / te OK, składnia exe OK).
- Wpis w pliku sieci: `node <max> <min> <nazwa> disconnector number <nr> state closed|open|earthed from <łańcuch> <podwieszenie>
  to <łańcuch> <podwieszenie> enddisconnector` (catenary_suspension: `disconnector`, `write_disconnector`; też jako wpis w pliku
  scenerii - simulationstateserializer, zapis edytora `catenaryblocks.kinds`). Punkt łańcucha = podwieszenie z jego listy → koniec
  przęsła (przęsło zaczynające się w nim, za ostatnim punktem - kończące się).
- Scena: `Disconnectors`, API `catenary_disconnector_*` (size/get/file/add/update/remove, `switch` po nazwie bez wielkości liter,
  `generation` - licznik zmian, `ends`, `point`, nowa nazwa `<plik>_odN`). Przełączenie eventem nie oznacza pliku do zapisu.
- Obwód: `link_input` w `catenary_power::build`: zamknięty - gałąź 0,5 mΩ, otwarty - nic, uszyniony - strona "to" zwarta z szynami
  (źródło 0 V, `earth`, bez wyłącznika; zasilacz tej sekcji wybija). Części połączone odłącznikiem (w każdym stanie) to dla zasilaczy
  jedna całość: zasilacz przyłącza się tylko w najbliższym miejscu, dalej prąd idzie przez odłączniki - otwarty odłącznik odcina
  sekcję także z tym samym zasilaczem. Izolator BEZ odłącznika z tym samym zasilaczem po obu stronach - zasilany z obu stron jak dotąd.
  Obwód przebudowuje się po zmianie `catenary_disconnector_generation()`.
- Event `disconnector`: `event <nazwa> disconnector <opóźnienie> <odłącznik> closed|open|earthed endevent` (world/Event.cpp).
- Edytor, strona Zasilanie: przy każdym izolatorze sekcyjnym przycisk „Odłącznik” (od podwieszenia przed izolatorem do następnego),
  sekcja „Odłączniki”: lista, numer, stan, usuwanie; znaczniki w widoku (Widok > Sieć trakcyjna > Odłączniki: zielony zamknięty,
  szary otwarty, czerwony uszyniony), klik w znacznik zaznacza go na stronie Zasilanie. Bez cofania (Ctrl+Z) zmian odłączników.
  Odłączniki między dwoma łańcuchami (granica zasilania, 101/102) - na razie tylko wpisem w pliku.
- Do zrobienia przy E: modele 0661-0677 z zamocowaniami 0541-0549 na słupie (wpis dostanie słup), połączenia 0641/0643/0651,
  dodawanie między łańcuchami w edytorze, ostrzeżenie o sekcji bez zasilania, cofanie.

## START TUTAJ – 2026-11-21 wieczór – obwód prądu nowej sieci (etapy A, B) i odgromniki (H)

**Wszystko w exe NIESPRAWDZONE** (testy tp / te / tsc / tk / tc / tt OK, składnia exe OK z nagłówkami - submoduły ref/glm, glad, glfw,
json pobrane do sprawdzania; OpenAL - atrapy w /tmp).
- **Solver** `world/catenary_power.h/.cpp` (bez zależności od symulatora): węzły = końce przęseł, gałęzie = przęsła (przewody jezdne
  + liny nośne równolegle z przekrojów typu sieci, + tor 0,015 Ω/km szeregowo), zasilacze = źródło z oporem wewnętrznym, dioda
  prostownika (bez prądu wstecznego, chyba że `recuperation`), wyłącznik szybki jak w starym kodzie (nastawa = MaxOutputCurrent,
  FastFuseTimeOut, FastFuseRepetition, SlowFuseTimeOut). Wyspy; rozkład LDLᵀ w obwiedni po odwrotnym Cuthillu–McKee, liczony od nowa
  tylko przy zmianie układu / stanu zasilaczy, co krok podstawienie (test: 20 000 przęseł 0,35 ms). Rekuperacja bez odbiorcy -
  przyjmowana tylko tyle, żeby napięcie nie przekroczyło `regen_limit` 3900 V. Wyspa bez zasilacza - 0 V.
- **Budowa obwodu** `catenary_power::build` (też bez symulatora, testowana): połączone przęsła z tym samym zasilaczem albo z nazwą
  kabiny (section) - jeden węzeł; różne zasilacze - przerwa (izolator sekcyjny, izolowane przęsło naprężenia); bieżnia wspólna z tym
  samym zasilaczem - łącznik między końcami bliżej niż 3 m; zasilacz kablem (0,005 Ω) do najbliższego końca swojej nazwy w każdej
  części; kabina (section) = szyna bez źródła, przyłączona tak samo (łączy tory). Części bez zasilacza (nazwa bez wpisu) - po staremu.
- **Symulator** `world/catenary_power_scene.cpp/.h`: przebudowa obwodu po `catenary_power_changed()` (wołane przy tworzeniu /
  wczytaniu od nowa / usuwaniu przęsła w catenary_scene_objects.cpp), przy zmianie liczby przęseł / zasilaczy albo parametrów
  zasilacza (edytor); krok `catenary_power_update( totaltime )` w simulation.cpp zaraz po Powergrid.update; `TTraction::VoltageGet`
  dla przęsła z m_catenary pyta najpierw obwód (pobór pojazdu - w następnym kroku, w środku przęsła). Stara sieć bez zmian.
  W logu: „Catenary power: N of M spans in the circuit, … feeders”. Panel debug (zasilanie): zasilacze nowej sieci ze stanem z obwodu.
  TTractionPowerSource dostał tylko gettery parametrów (`nominal_voltage()` itd.).
- Plik `data/traction_power.txt` (opcjonalny): rail, feeder, cabin, leakage, regen_limit, opory właściwe przewodów.
- **Odgromnik 7310**: wpis `arrester` w traction_supports.txt (pola jak earthing_arm: mount wg głębokości, back, wire, plate), klucz
  słupa `arrester` (1701 → 7310-03 + tył 7310-00; 1711 to samo co 1701 - dopisać, gdy 1711 dostanie wpis słupa; 161x → 7310-01
  ZAŁOŻENIE - użytkownik nie wie, jakie wykonania mają 161x i dwuteowniki 166x, w katalogu ich nie ma; 166x bez odgromnika), wpis
  podwieszenia `arrester <m niżej>`, edytor: strona słupów „Odgromnik 7310” + „Odgromnik niżej o (m)”. Przy szczycie słupa (plate pod
  wierzchem), od strony toru, z przechyłem słupa; tekstura z modelu (skin none); linka 9812-6 jako bryła miedziana łukiem ~4 m do
  liny nośnej 1 m wzdłuż toru od uchwytu liny (tylko w łańcuchu). ZAŁOŻENIA: punkt `wire` (0, −0,30, 0,15) i plate 0,10 na oko - do
  poprawki wg modeli; uchwyt równoległy na linie (5560/5500/5570/5550) bez modelu; na bramkach (7310-04) jeszcze nie.
- Granica zasilania w środku przęsła z izolatorem (21.11 20:52, użytkownik: „za izolatorem napięcie zniknęło, ale dopiero od
  następnego przęsła”): przęsło z przerwą (`gap contact`) to w obwodzie dwie gałęzie - od końca 0 do przerwy (zasilacz przęsła)
  i od przerwy do końca 1 (sekcja za izolatorem); z sąsiadami łączy się bez względu na nazwy. Pantograf podaje miejsce na przęśle:
  `TTraction::VoltageGet( u, i, Along )` (DynObj liczy Along jak pantograph_arcing), pobór w tym miejscu gałęzi (spadek I·R·f·(1−f)).
  Ślizg w samej przerwie - po bliższej stronie (mostkowanie przerwy - etap G). Część przęsła bez zasilacza daje 0 V.
- Izolatory sekcyjne w edytorze (21.11 20:35, użytkownik: „wizualizacja jest, ale nie da się kliknąć i nie trafia idealnie w izolator”):
  znacznik liczony teraz w środku izolatora na przewodzie jezdnym (section_layout_of, jak przerwa w przęśle; wcześniej średnia zer
  modeli części - zera są na końcach, część wisi na linie), a sam znacznik da się kliknąć (`intent_detail::insulator`,
  `catenary_insulator_hit`): zaznacza słup przed izolatorem, jak klik w model izolatora. Czemu klik w model nie działał - nie wiem
  (w trybie narzędzia sieci kliknięcia idą przez intencje narzędzia, nie przez wybór węzła); do sprawdzenia, czy znacznik wystarcza.
- MSVC (21.11 20:23, użytkownik): C2036 „catenary::solid_vertex *: nieznany rozmiar” - argument domyślny `= {}` typu
  std::vector<niepełny typ> w catenary_span.h (od commita z linkami 9811, 20.11) MSVC sprawdza przy deklaracji w każdym pliku
  bez catenary_network.h; gcc tego nie łapie. Argument domyślny usunięty. NIE dawać argumentów domyślnych z kontenerami typów
  tylko zadeklarowanych.
- G: (21.11 16:40): traction_supports.txt md5 1317539a8d2fb8d07a375e68c4c7129c, traction_power.txt 9032d0c307ef9d16da95d63cb3b06657,
  lang/editor_pl.po c995d1170e2b54e36952e92b4a6034aa (wersja z G: + 5 wpisów odgromnika); kopie *_przed_odgromnikami_20261121.
- Do sprawdzenia przez użytkownika: (1) jazda po nowej sieci - napięcie spada z odległością od podstacji, w panelu debug prąd
  zasilacza; (2) izolator sekcyjny z wyłączonym zasilaczem (podstacja wyłączona → 0 V za izolatorem); (3) przeciążenie → wyłącznik
  szybki i ponowne załączenia; (4) odgromnik na 161x i 1701, punkt linki.

## START TUTAJ – 2026-11-21 popołudnie – plan fizyki prądu (tylko notatki)

- ZASILANIE.md: nowy plan „od A do Z” (solver obwodu prądu stałego tylko dla NOWEJ sieci, stara `node traction` po staremu;
  szyny jako powrót – na start szeregowo w gałęzi przęsła; podstacje z odpływami i wyłącznikami szybkimi, kabiny sekcyjne z szyną
  zbiorczą, odłączniki ze stykiem uszyniającym, awarie). Etapy A–J, zaczynamy od A (solver + testy na atrapie). Liczby wstępne
  z artykułów (3,3 kV, BWS 3150 A, ~13 km). Głowacki przeczytany (OCR rozdz. 2.1, 9.2, 10.1): zasady (uzależnienie zasilaczy,
  kabiny −20 % nastaw, −50 % spadku, odłączniki granic normalnie otwarte, numeracja OKZ), liczb podstacji nie podaje.
- Model odgromnika 7310 użytkownik ma już na dysku, podział jak przy innych mocowaniach na śruby z płaskownikiem: **7310-03** =
  odgromnik razem z przednią częścią mocowania, **7310-00** = regulowany tył (śruby + płaskownik) do 03 – jak tył 6130-00 przy 6130.
  Wykonania: **-01** słupy stalowe ceownikowe, **-03** słupy betonowe 1701/1711, **-04** dźwigary bramek (mocowane pionowo
  od góry na dźwigar). -01 i -04 bez tyłu – śruby hakowe w modelu. Śruby i nakrętki NIE jako osobne submodele (bez skalowania
  po szerokości) – użytkownik po pierwszym wstawieniu poprawi modele na oko, żeby leżały.
- Stan starego kodu (do pamięci): `section` w tractionpowersource to tylko etykieta sekcji (nie źródło), `psNode` nieużywane, przy
  wyłączeniu jednego z dwóch zasilaczy przęsło dostaje 0 V (Traction.cpp „if either power source is out, so are we”) – w starej
  sieci zostaje, nowa sieć to naprawia.
- Odgromnik 7310: w modelu od lica słupa w −Y (jak 4610 / 6130), zero na płaszczyźnie przylegania, punkt wpięcia linki 9812-6.

## START TUTAJ – 2026-11-21 – tereny górnicze (tylko notatki)

- ZADANIA.md: nowa sekcja „tereny górnicze: osiadanie i nadstawki” (osiadanie konstrukcji względem toru, nadstawki na słupy,
  walidacja odległości od dźwigara tylko jako ostrzeżenie, elementy ESN na podkopy górnicze). Kodu brak – czekamy na modele
  od użytkownika. Przy okazji potwierdzone: przęsło naprężenia z samymi przewodami wprost na poziomej rurze i odciągiem z drugiej
  rury to katalogowe 079x (rodzina już jest w traction_catalog.txt, przeznaczenie i hk z „(?)”).

## START TUTAJ – 2026-11-19 wieczór – stara prowadnica 0454, lista „nietypowe z terenu”

- Stara prowadnica ciężarów 0454 (testy tt/ts/te/tsc/tk/tc/t OK, składnia exe OK, w exe NIESPRAWDZONE): kotwienie `guide old`
  (edytor: „Prowadnica ciężarów”). W urządzeniu `old_guide 5060-01 0.20322 rings 2.30 3.80 rod 5050-01 -0.1775 0.0 0.03 count 4
  turn 45` i `ring_brackets` (nogi bramek 4550-05 / -06, 1901 4550-07; otwór 0,04 / 0,029 z modeli). Oś stosu = oś pierścieni
  (0,04 + 0,20322 od czoła). Bez wsporników na słupie – rura 5070 i uwaga. Ciężary 6322 (Ø400) – uwaga, że nie przejdą.
  Pręty: 4 co 90°, od 45° od ucha – wniosek z rzutu na karcie 0454 (2 pręty widoczne), zdjęć brak. Wysokości pierścieni ZAŁOŻENIE.
  Szczegóły w KOTWIENIA.md §7. G: `data\traction_tensioners.txt` md5 37de73c3aeb5d75868fd1263c7f423e9, `lang\editor_pl.po`
  md5 10a9926ac198b49bc81081e20e6a649e (na G: są też wpisy geoportali, których nie ma na siec-gl46 – dopisywać, nie nadpisywać).
- ZADANIA.md: nowa sekcja „nietypowe z terenu” (zwisy bez niczego / z samymi mocowaniami / z wiszącymi izolatorami, to samo na
  słupach, konsolety bez wysięgników, zwisy luzem pod mostami i w halach) – część ręcznego składania wysięgników.
- Izolator sekcyjny żywiczny w sieciach z dwiema linami (32, 35): 7150 + 2×5120 także w dolnej linie (`catenary_span_point(..., Rope)`
  – 1 = dolna lina z przęsła). Linki „V” zostają przy górnej. W exe NIESPRAWDZONE (atrapa testów nie liczy przęseł).
- Przegląd MODELE_DO_ZROBIENIA (19.11): poprawki z sekcji L już zrobione w modelach; 0455 – modele uchwytów są, brak tylko słupów
  (wyk. 1–3, 8); karty 0331/0333 przeczytane (części w MODELE.md G); 9811-1 to linka. Kopia na G: md5 4eaa4c1f79d1491ee8b112b5f81068cf.
- Izolowane przęsło naprężenia (`isolated start|end`): zamiast brył 7150-01 + 2×5120-01 na każdej linie i każdym przewodzie (z przęsła wg
  typu, `catenary_span_point(..., Index)`; bez typu – po jednym na linę i przewody w linii prostej), 2 m od słupa krzyżowego, z przerwą
  `gap` w przęśle (gdy nie ma tam izolatora sekcyjnego). `span_part` – wspólne stawianie części przęsła (wyjęte z section_insulator).
  Test te. Użytkownik 20.11: „chyba będzie spoko”.
- Maszty bramek 30xx/31xx: `steady_console 4690-04` (belka wysięgów 0167, karta 0519 wyk. 4 „kratowy 600” = słup bramki); maszty czytają
  `console` / `steady_console` jak słupy. Test tc. G: `traction_supports.txt` md5 ea76bb4bbf68243a8641c4b2e9f4ba3c.
- Linki Cu 9811 proceduralnie (użytkownik 20.11: „spoko, na 21:9 34 cale nie widzę, żeby linki znikały”): część z `solid <promień>`
  w traction_cantilevers.txt → w złożeniu podwieszenia z łańcucha zamiast modelu rura (`Suspension.copper`), dołączana do przęsła
  (`attach_span_solids`: podwieszenie na początku przęsła, ostatnie – w przęśle przed nim; `Chain.span_rope` trzyma resztę brył) i
  rysowana kolorem przewodów (`catenary_solid::copper`, scenewalk). Poza łańcuchem – dalej model linki. Po resolve wszystkie przęsła
  dostają linki od nowa (podwieszenia składają się po przęsłach). Role: 9811-03 (L35 ~7,5 mm) – odciągi 0311–0326, lina ramion
  105x/125x/127x (`rope_arms`), linka V 1267–1269 / 1287–1289; 9811-01 (L16 ~5,1 mm – ZAŁOŻENIE) – linka 108x. Generator
  (gen_cantilevers.py) zmieniony, plik wygenerowany od nowa (CRLF z generatora → LF w repo). Test te (odciąg w łańcuchu bez modelu
  linki). G: md5 ee0a68a6468aad213ecbe9dcd7b87f39. `catenary_span.h` zmieniony (struct catenary_solid) – dłuższa przebudowa.
- Plan ręcznego składania wysięgników: SKLADANIE_RECZNE.md (3 pytania do użytkownika na końcu).
- Składnia exe w nowym kontenerze: `/tmp/syn.sh` (opis w sekcji 16.11 02:00 i niżej 25.10) – trzeba odtworzyć.

## START TUTAJ – 2026-11-18 01:25 – zakresy ±2,5 m, opaska w 128x

- Zakresy (użytkownik 18.11, „1 m nadal za mało”): stay_shift, strut_shift, rope_shift, cord_shift ±2,5 m; stay_gap i arms_spread
  0…2,5 m (plik, suwaki, wpasowanie zagnieżdżonego). Dobór rury przy przesuniętym mocowaniu: 12 najbliższych długości z rodziny
  (było 7).
- Linka na opaskę w 128x / 120x (linka V do liny, `vee`): przy `cord_band` jedna linka od obejmy na wysięgu do ucha opaski zamiast
  V (`assembler::cord_band`, wspólne dla `stretch` i `vee`). Nie wiadomo, czy w terenie przy opasce zostaje V – zapytane.
- Łapki na linie (`setarms` + `armropes`: 127x, 125x, 105x i podobne) pochylane SAME (bez suwaka – użytkownik) wokół osi przewodu
  w stronę ucha liny: kąt tak, żeby punkt holder zestawu leżał na prostej od przewodu do ucha liny (`arms.tilt` w wynikach; 1270
  przy mocowaniu +0,3 m: 8,6°). Rozstaw lewo–prawo (`arms_spread`) bez zmiany kąta wokół pionu – użytkownik: „lewo prawo działało”
  (krótko było obracanie wokół pionu – cofnięte).
- `stay_hole <n>` – otwór końcówki odciągu (4400), w który wchodzi sworzeń, od ucha od 1 (klucz `#stay_end_hole`, `chain` w assemblerze
  bierze tylko ten otwór i nie ostrzega o odstępie); w edytorze lista „Sworzeń w 4400-xx”, automatycznie pokazuje otwór z
  `stay_clamp.hole`. 1112-1: auto otwór 5 (0,267 m), wymuszone 1…4: 0,586 / 0,501 / 0,420 / 0,342 m.
- Uchwyt liny 4140 przy linie na opaskę (`cord_band`): wisi swobodnie – linia hak–koniec pionowo (było: w linii z linką, której już
  tam nie ma).

## START TUTAJ – 2026-11-18 01:15 – 128x z łapkami

Użytkownik 18.11: 1280–1286 wstawiały się bez łapek. W danych (G: i repo, od generatora 17.10) karty 128x nie miały roli `arms`
(`arms_for` nie znał grupy 128) i wskazywały puste rejestracje 112x-3/-4. Z tabel kart (tom 3, `z- KATALOG 3 -z.pdf` s. 161–167,
23-1280…1286): wyk. 3 i 4 – poz. 25 6206-1 ×2, poz. 5 4110-1 ×2, poz. 12 4260-2 (ramiona podwójne, odsuw od słupa). Dopisane:
`role arms 6206-1111 role arms_bracket 4260-02`, rejestracja `126x` (rura 0,2880 – ucho 4260 w punkcie zawieszenia 6206-1, obejma
linki −1,35 jak 126x), 1280 `mount steady 0.2880` (jak 1260). Solver: 1280–1286 wyk. 3/4 – 18 części, 5 ramion (para + 4110 +
wspornik), bez ostrzeżeń. G: `data\traction_cantilevers.txt` md5 1de397061fd393d01b033206f85b904f (CRLF); repo tests/catenary/data
(LF) i `etap0/gen_cantilevers.py` (arms_for grupy 128, rejestracja 126x) zgodne.

## START TUTAJ – 2026-11-18 00:45 – dowolnie wiele wysięgników na słupie / zwisie

**Użytkownik 18.11:** parasol, rozstawione, w osi, zagnieżdżone – każde swoim tokiem, niezależnie; wspólne tylko obiekty nadrzędne
(słup / zwis, konsole, bramka). Do 6 (2 rozstawione + 1 w osi na stronę), z zagnieżdżonymi i 8, teoretycznie więcej – w realu raczej
niemożliwe (udźwig), ale edytor ma pokazać pełną elastyczność. ZGODNOŚĆ WSTECZ NIEPOTRZEBNA (eksperymentujemy, nikt nic nie
zawiesił). Konsola 4890 mocuje się tak samo na zwisach 4850 i 4840. Zakres stay_shift / strut_shift zwiększony do ±1 m (brakowało).

**Zrobione (testy t/ts/te/tsc/tk/tt OK, nowy test 6d: 6 wysięgników na słupie; składnia exe OK; w exe NIESPRAWDZONE):**
- Scena: `pole_group` – wysięgniki z punktami i słupem tego samego typu w tym samym miejscu (0,05 m) jednego pliku; `assemble_group`
  składa je razem: słup stawia pierwszy (najniższy numer), konsolę na każdej stronie pierwszy rozstawiony z tej strony (strona – od
  słupa do przewodów, względem pierwszego); mocowania wspólne: rozstawieni po stronie parami na konsoli (`spread_mounts`), w osi po
  obu stronach pary od najdłuższego (`umbrella_mounts`, 4640-4670); zagnieżdżone nic nie dzielą. `umbrella` i `shared_pole` NIE
  mają już znaczenia przy składaniu (dalej czytane i zapisywane, edytor nowych nazw nie nadaje); `earthing_pole` = pierwszy z grupy;
  przechył słupa tylko przy jednym wysięgniku.
- Edytor: sekcja „Wysięgniki na tym słupie: N” – lista wszystkich (klik zaznacza; rozwiązuje też klikanie w zagnieżdżony), przyciski
  parasol / rozstawione / w osi / zagnieżdżony bez ograniczeń „tylko gdy jeden”; przeciąganie słupa / zwisu przesuwa całą grupę
  (zwis: każdy wysięgnik po dźwigarze, rozstawieni z punktem na konsoli, zagnieżdżone wpasowywane). `nested_pair` – w osi po tej
  samej stronie: zewnętrzny = najdłuższy.
- NIEZROBIONE: konsola 4890 na zwisach – w traction_supports.txt zwisy 4840 / ESN-544 mają tylko `steady_console 4690-05`; trzeba
  dopisać `console 4890-xx` – ZAPYTAĆ, które wykonanie (01 ceownik, 02 dwuteownik, 03 161x, 04 „nie wiadomo, może bramki”). Obrót
  zwisu (`turn 90`, skośny dźwigar) z konsolą niesprawdzony.

## START TUTAJ – 2026-11-18 00:15 – korekty wysięgnika z terenu

**Prośba użytkownika (zwis na Brochowie: rura o parę wykonań krótsza, uchwyt liny przesunięty po rurze, szerszy rozstaw łapek
w 127x, przesuw 4070 po ukośniku, obejma linki na 6011/6111 regulowana).** Użytkownik prosi, żeby NIE nazywać ręcznego składania
„pizzą” (to było jednorazowe porównanie) – mówić „ręczne składanie wysięgników”.

**Zrobione (testy t/ts/te/tsc/tk/tc OK, składnia editormodecatenary.cpp OK, solver sprawdzony skryptem na 1270-3, 1271-3, 751-2;
w exe NIESPRAWDZONE):** w sekcji „Korekty” panelu wysięgnika, tylko w trybie eksperta, „Korekty z terenu”:
- „Rura: <rola>” – dowolne wykonanie tej samej rodziny (6001, 6002, 6003, 6007, 6011, 6111 – tylko role, które karta ma), jako
  `override <rola> <część>`; solver ostrzega, gdy rura nie sięga (np. 1271-3 z 6001-01: „0,797 m too short for the head_clamp”).
- `stay_gap <m>` – odstęp 4070 od uchwytu głównego wymuszony (min = zalecany = max w `rules.stay_gap*` assemblera, klucz
  `#stay_gap` w overrides wejścia solvera); otwory końcówki odciągu są skokowe – najbliższy (0,40 → 0,426).
- `arms_spread <m>` – połowa rozstawu członów zestawu ramion wzdłuż toru (zestawy z „member”, np. 6203-1111: ±0,13), `#arms_spread`.
- `rope_shift <m>` – lina nośna poziomo wzdłuż wysięgnika (+ do konstrukcji) w `rope_of` / `entry_points`: łańcuch i uchwyt 4140
  idą za nią.
- `cord_shift <m>` – obejma linki na wysięgu pomocniczym (punkt `registration` assemblera, Y + przesunięcie), `#cord_shift`.
- Korekty zostają przy zmianie karty / przeciąganiu (`keep_lifted`).
- (00:50) Rura: „automatycznie (karta X)” = karta albo dobór przy przesuniętych mocowaniach; każde wykonanie z listy (także karty)
  wymuszane jako override (wcześniej wybór karty nie wymuszał jej, gdy stay_shift dobrał inną).
- (00:50) `cord_band <część> <m>` – linka z 6011 na opaskę na ukośniku zamiast do uchwytu liny (Brochów): opaska na osi ukośnika
  w odległości od uchwytu głównego, -2,5…+2,5 m, + w stronę konstrukcji (`stretch` roli cord w assemblerze, rola części `cord_band`), linka do jej
  ucha. Opaska domyślnie 4500-01 (użytkownik 00:40), do wyboru z części kind clamp / head; 4500 (punkt „eye” w modelu) stawiana jak
  w 100x – ucho w dół (+z modelu wzdłuż strut.down), obejma bez punktu „eye” – jak uchwyt główny.

## START TUTAJ – 2026-11-17 wieczór – uwagi użytkownika po teście (16.11 + zagnieżdżone)

**Uwagi użytkownika 17.11 ok. 22:45 i co zrobione (składnia exe OK, testy te/tsc/tk/tc OK, w exe NIESPRAWDZONE):**
1. Izolator 0301 przewodu wzmacniającego: odchylenie działa „zajebiście” w obie strony; maks. 75° zamiast 80° (wbijał się
   w wysięgnik) – `kFeederSwingMax`.
2. Uchwyty uszynienia / przewodu wzmacniającego na bramkach: metr od skraju jako domyślne – „idealny”.
   - Zaznaczanie wprost: klik w uchwyt / wysięgnik uszynienia → strona Uszynienie, zaznaczony najbliższy słup sekcji
     (`catenary_scene_part_owner` rodzaj 5).
   - Bramki obrócone naprzemiennie (zero raz po prawej, raz po lewej) – lina szła zygzakiem: `earthing_previous` zwraca teraz miejsce
     liny na poprzednim słupie (na bramce – punkt uchwytu na dźwigarze, liczony po kolei od początku sekcji), nie oś zwisu (oś
     zwisu leżała w połowie obu skrajów, wybór skraju był przypadkowy).
   - Przycisk „Na drugi koniec”: uchwyt 1 m od drugiego końca dźwigara, wysięgnik (6132, 4950) obrócony („Obróć”).
3. Izolatory sekcyjne: „pięknie działa”. Dodane: znacznik w widoku (Widok > Sieć trakcyjna > Izolatory sekcyjne) z zasilaczem przed
   i za (`catenary_chain_insulators`), klik w izolator zaznacza słup przed nim na stronie słupów (rodzaj 6).
4. Ogranicznik 0561 przy „V”: „prawie dobrze, brakuje ok. 10 cm” – albo dłuższy, żeby objął całość, albo krótszy, tylko na przewód
   przechodzący 1 cm nad drutem. NIEZMIENIONE – zapytać użytkownika, który wariant.
5. Wysięgnik zagnieżdżony: wstawia się, mocowania się mijają. Spadek do 2 FPS przy zaznaczonym – sprawdzenie pary (dwa pełne
   składania) liczone co klatkę → teraz tylko po zmianie któregoś wpisu (`nested_key`). Zwis nie jechał przy przeciąganiu (para
   brana jak parasol) → przeciąganie zwisu przesuwa oba (`catenary_apply_to`, jedno cofnięcie na całe przeciąganie), wewnętrzny
   dostaje zwis zewnętrznego i jest wpasowywany od nowa.
6. Zasilanie: nie dało się wstawić zasilaczy (tractionpowersource) ani łatwo zmienić zasilacza przed / za izolatorem. Nowa strona
   „Zasilanie” (strona 6, przycisk na pasku): nowy zasilacz (nazwa, napięcie, rezystancja, prąd, wyłączniki, rekuperacja, kabina
   sekcyjna) wstawiany LPM na mapie; lista zasilaczy scenerii; zaznaczony – zmiana parametrów, przesunięcie LPM, usunięcie; zasilacze
   dorobione przez symulator (nazwa z łańcucha bez definicji w scenerii) – „wstaw pod tą nazwą” nadaje im miejsce i zapis; lista
   izolatorów sekcyjnych z zasilaczem przed (pierwszy – zasilacz łańcucha, do zmiany) i za (do zmiany). Znaczniki zasilaczy w widoku
   na tej stronie.
   ZAPIS: zasilacze to zwykłe wpisy node … tractionpowersource … end w plikach warstw. Po zmianie edytor przepisuje WSZYSTKIE zasilacze
   każdej warstwy (bez szablonów) jak bloki sieci (`catenary_power_lines`, editormode.cpp save): blok „tractionpowersource” zamyka się
   gołym „end” (scenelayerssave.cpp node_definitions); warstwa, która dostaje zasilacze, dostaje też od nowa swoje wpisy sieci inline
   (bo bloki wszystkich rodzajów z listy są z niej usuwane). Położenie przez `context_insert().to_local`. Usunięty zasilacz zostaje
   w Powergrid do ponownego wczytania (przęsła mogą go trzymać), tylko nie jest zapisywany ani pokazywany. Bez cofania (Ctrl+Z).
   NIESPRAWDZONE: zapis do pliku warstwy z blokiem origin, zasilacze w szablonach (pomijane).
7. Wysięgnik zagnieżdżony: przy tej samej odległości od osi toru nie da się kliknąć wewnętrznego – w sekcji „Drugi wysięgnik”
   przycisk „Zaznacz wewnętrzny / zewnętrzny”.

## START TUTAJ – 2026-11-17 13:40 – wysięgniki zagnieżdżone na jednym zwisie

**Prośba użytkownika 17.11 (zdjęcie: zwis bramki, Wrocław Brochów):** dwa wysięgniki na jednym standardowym zwisie, jeden schowany
w drugim, oba z liną nośną i przewodami – dwa łańcuchy TEGO SAMEGO toru (przęsło naprężenia albo coś rozjazdowego). Karty brak –
składane na oko z istniejących wysięgników. Użytkownik: „nie rób z tego rzeczy oczywistej” – znane jedno takie miejsce.

**Zrobione (składnia editormodecatenary.cpp OK, w exe NIESPRAWDZONE):**
- Edytor, sekcja „Drugi wysięgnik”, TYLKO w trybie eksperta, gdy na słupie/zwisie jest jeden wysięgnik: „Wysięgnik zagnieżdżony”
  (`catenary_nested_create`). Nowy wpis `shared_pole` na tym samym słupie/zwisie, karta z ustawień zewnętrznego, przewody
  `kNestedStagger` 0,20 m bliżej słupa (dalej odsuw z panelu). Bez nowej składni pliku – para = dwa wpisy na jednym słupie, bez
  `umbrella`/`spread`, jeden z `shared_pole` (`nested_pair`).
- `catenary_nested_fit`: mocowania wewnętrznego wchodzą między mocowania zewnętrznego przez `stay_shift`/`strut_shift` (±0,5 m,
  czyli tylko wysięgniki rurowe 7xx/10xx/11xx/12xx), tylko tyle, ile trzeba; odstęp osi śrub `kNestedGap` 0,20 m. Sprawdzenie
  w panelu (zielone / pomarańczowe z opisem) + przycisk „Wpasuj do środka”. Po zmianie karty zewnętrznego NIE wpasowuje się samo –
  panel pokazuje problem.
- ZAŁOŻENIA do potwierdzenia: odstęp mocowań 0,20 m; przewody wewnętrznego 0,20 m bliżej słupa.
- `lang/editor_pl.po` + 14 wpisów.

**Do sprawdzenia w exe:** wstawienie na zwisie bramki, czy zwis stoi raz, czy mocowania nie wchodzą na siebie, odpięcie do drugiego
łańcucha, usunięcie zewnętrznego (wewnętrzny przejmuje zwis – istniejący kod usuwania).

**Pytanie użytkownika 17.11 (do rozpatrzenia, NIEZACZĘTE):** odciąg na przewodach idących do kotwy (zdjęcie: ramię odciągowe na
przewodach schodzących do kotwienia) oraz odciąg od słupa idący PRZEZ przewody idące do kotwy i dalej do przęsła docelowego.
Stan kodu: odciąg sieci (karty 0311–0326, `pulloff`) jest zwykłym wpisem na liście łańcucha; `pulloff_run` przyjmuje kotwienie jako
koniec rozpiętości, ale ostatnie przęsło do kotwy rysuje urządzenie naprężające bez wieszaków, a `pulloff_ropes` liczy linę jak
w przęśle z wieszakami – niesprawdzone, raczej źle. Wariant „przez” pasuje do `pull_from` (odciąg wielotorowy 0315/0316), tylko
w obrębie dwóch łańcuchów jednego toru. W edytorze nie ma sposobu wstawienia odciągu w przęśle do kotwy.

## START TUTAJ – 2026-11-16 23:15 – zrzutka na nowy czat

**Jak pracujemy:** bez zmian (wyżej w sekcji 02:00): commit na `siec-gl46` → push → merge do `wszystko-gl46` → push; notatki w tym
samym commicie; dane na `G:\Maszyna2510\data\`, tłumaczenia `lang\editor_pl.po` (CRLF, md5 po zapisie). Test na prawdziwych danych
użytkownika: `G:\Maszyna2510\scenery\l61\siec\l61_siec_nowa.scm` (lk61_dev.scn) – wczytany w atrapie testów (komentarze `//`
trzeba wyciąć, `hvNext` łączyć po końcach przęseł, `catenary_span_assign` z typem z treści przęsła). Dostęp przez most: G:\Maszyna2510
i E:\SYF\INNE\PDF\Katalog ESN (katalogi; tom 2 ma warstwę tekstu tylko na pierwszych stronach, reszta OCR / okiem).

**Zrobione 16.11 wieczorem (wszystko wypchnięte; w exe NIESPRAWDZONE – użytkownik zrobi pull i przebuduje):**
1. Izolatory 0301 przewodu wzmacniającego odchylane przez przewód (wypadkowa naciągu i ciężaru, ciężar izolatora z uchwytem
   10,5–11 kg, maks. 80°) – sekcja niżej „16.11 wieczór”. Koniec przewodu wzmacniającego bez kotwienia → log (użytkownik: niemożliwe).
2. Ogranicznik 33-0561 przy przewodzie rozjazdowym w „V” (rola dolny/górny dla całego odcinka, jeden ogranicznik od pierwszego do
   ostatniego przejścia) – sprawdzić na lk61_dev przy s0108.
3. Izolatory sekcyjne (7210/7150/5120/7230/7500) w spadku liny / przewodu.
4. Uszynienie i przewód wzmacniający na bramce przypięte do dźwigara (`shift` = od końca przy słupie 0; domyślnie 1 m od skraju przy
   poprzednim słupie sekcji), suwak w zakresie dźwigara + „Wg poprzedniego słupu”.
5. Pył (shader): drobne oktawy szumu wygaszane z odległością, wgrane na G:. Spadek klatek okazał się od ORTOFOTO (nie od pyłu):
   ortofoto robi w głównym wątku wysyłanie tekstur (kafel 4K = 64 MB naraz), dopasowanie do terenu i budowę geometrii – NIE RUSZAMY
   (użytkownik przekaże uwagi koledze; jeśli odpowie, że to przez sieć – wtedy przerobimy).
6. Rozeznanie w katalogach: `ZASILANIE.md` (odłączniki 0661–0677 + zamocowania 0541–0549, odgromniki 0681–0684, połączenia 0639–0656,
   iskiernik J-250 0831), `MODELE.md` – lista modeli od A do Z (kopia na G: `models\siec_trakcyjna\MODELE_DO_ZROBIENIA.txt`), z
   odciągami prętowymi słupów kotwowych (tom 4: 1540–1590, głowice 1321–1385, fundamenty 1411/1495/1497).

**Użytkownik sprawdza 17.11 (po pullu i przebudowie):** (a) czy zasilacze za izolatorami sekcyjnymi działają (lok traci napięcie
za izolatorem przy wyłączonym zasilaczu); (b) punkt 4 – uchwyty na bramce; (c) punkt 2 – ogranicznik przy s0108; (d) punkt 3;
(e) punkt 1 na łuku.

**Następne (kolejność):**
1. Zwisy bramek przesuwane w edytorze nie trzymają się osi dźwigara („wyznaczają środek dźwigara przy wstawieniu, potem jadą lokalną
   osią”) – zbadać przesuw zwisu w `editormodecatenary.cpp` (przeciąganie zwisu po dźwigarze, 30.10) przy skośnej bramce.
2. Zasilanie wg ZASILANIE.md: podstacje, odłączniki ze stanem otwarty/zamknięty (zwiera sekcje), odgromniki jako model; odłączniki na
   osobnej teksturze `odlaczniki_*` (użytkownik 16.11). „Opus magnum”: wyjść z kabiny i przełączyć odłącznik na słupie (też pod
   multiplayer) – najpierw sprawdzić, co MaSzyna umie poza kabiną.
3. Odciągi prętowe słupów kotwowych (kod: przy słupie kotwowym w przedłużeniu linii kotwienia) – po modelach.
4. Atlas `siec`: użytkownik planuje warianty zużycia + przepakowanie UV + maski z vertex colorów – kod bez zmian (nazwy zostają).

## START TUTAJ – 2026-11-16 wieczór – izolatory przewodu wzmacniającego odciągane przez przewód

**Prośba użytkownika 16.11 (zdjęcie: izolator na końcu wysięgnika wyraźnie odchylony w stronę przewodu):** izolatory obrotowe
0301 przewodu wzmacniającego mają się odchylać tak, jak ciągnie je przewód – „tam jest największy efekt”.

**Zrobione (testy te/tsc/tc/tk OK, składnia catenary_scene.cpp z nagłówkami exe OK, w exe NIESPRAWDZONE):**
- `earthing_feeder_pull()` (catenary_scene.cpp): wypadkowa sił, którymi przęsła do obu sąsiednich słupów ciągną zacisk – naciąg
  poziomy `tension` przewodu w stronę każdego sąsiada + składowa pionowa z paraboli przęsła `H·h/a − w·a/2` (h – różnica wysokości
  zacisków, a – długość w planie, w – ciężar przewodu na metr). Izolator wisi w `eye` wzdłuż tej siły: `earthing_place_of(…, Pull)`
  obraca 0301 najkrótszą drogą (oś −Z modelu na kierunek siły), przewód w jego punkcie `wire` na tej osi.
- Wszystkie miejsca, które stawiają uchwyt albo biorą punkt przewodu (stawianie części, lina w przęsłach, kotwienie, punkt izolujący,
  tekst w edytorze) idą przez `earthing_place_at( sekcja, słup, place )` – izolator i przewód zawsze w tym samym miejscu.
- Punkty sąsiadów i zacisku do liczenia siły – NIEODCHYLONE (jednoznacznie, bez iteracji; różnica o długość izolatora na przęśle
  kilkudziesięciu metrów pomijalna).
- Wynik (test 6a8, AFL185, przęsła 60 m, środkowy słup przesunięty w bok o 4 m ≈ łuk R 450 m): izolator na tym słupie odchylony
  o ok. 50° do środka łuku, na sąsiednich ok. 31°; na prostej przy równych przęsłach pionowo. Fizycznie się zgadza (siła boczna
  T·a/R ≈ 530 N przy ciężarze przęsła ≈ 440 N) – na łukach odchylenia są duże, jak na zdjęciu.
- ZAŁOŻENIA (do potwierdzenia z użytkownikiem): (1) maks. odchylenie od pionu 80° (`kFeederSwingMax`) – nie wiadomo, kiedy izolator
  zahacza o wysięgnik (użytkownik 16.11: „może ciut za dużo” – zostaje, skręcimy, gdy będzie się ewidentnie wbijał); (2) ciężar
  izolatora z uchwytem i zawieszką (użytkownik 16.11): izolator 6,2 kg + uchwyt 1,3 + zawieszka 2,5–3,1 → razem 10,5 kg (AFL95)
  … 11 kg (AFL240), pomiędzy liniowo wg masy przewodu; izolator jak pręt na przegubie – jego ciężar liczony w połowie, reszta na końcu
  (prostuje izolator: na teście 6a8 g3 ok. 46° zamiast 50°); (3) koniec sekcji „na wysięgniku” (jeden sąsiad)
  – izolator pionowo, chyba że na tym słupie zaczyna/kończy się inna sekcja tego samego przewodu (wtedy drugi sąsiad z niej); sam
  naciąg położyłby izolator poziomo; użytkownik 16.11: zakończenie przewodu wzmacniającego bez kotwienia na izolatorze 0301 „jest
  niemożliwe” – taki koniec (bez 23-0419 i bez innej sekcji tego przewodu na słupie) idzie do logu; edytor nadal pozwala go wybrać
  (DO USTALENIA: czy edytor ma wymuszać 23-0419 na końcach); (4) koniec z kotwieniem 23-0419 – bez zmian (łańcuch zamiast uchwytu); (5) uszynienie (6120/6130,
  zacisk sztywno na wysięgniku) – bez odchylania.

**Do sprawdzenia w exe:** łuk z przewodem wzmacniającym – kierunek odchylenia (do środka łuku), czy przewód trafia w zacisk 0301,
czy izolator nie wchodzi w wysięgnik / słup przy dużych kątach; 4950 na bramkach (też się odchyla).

**16.11 ok. 22:00 (testy t/te/tsc/tc/tk OK, składnia exe OK, w exe NIESPRAWDZONE):**
- Ogranicznik 33-0561 przy przewodzie rozjazdowym w „V” (przechodzi nad szlakowym i wraca; lk61_dev, s0108 – odtworzone z pliku
  l61_siec_nowa.scm: l8_16/l8_17 nad l7_13, przejścia 1,07 m od siebie, różnice +1,28 / −0,84 cm): wcześniej każde przejście
  osobno, więc w jednym ogranicznik siadał na przewodzie rozjazdowym. Teraz `crossing_points` (|różnica| < 3 cm, ze znakiem) dla
  przęsła z sąsiednimi × odcinek drugiego łańcucha z sąsiednimi; dolne = suma różnic > 0 (remis – nazwa); `group_crossings`:
  przejścia na jednym przewodzie (3 cm w bok, do 25 m) → jeden ogranicznik; ponad 2 m – `spread`: przewód 1 m przed pierwszym
  i za ostatnim przejściem, zaciski 0,9 m (użytkownik: „zamykał całość przed pierwszym przejściem i kończył się za drugim”).
  Rysuje przęsło, w którym leży środek. `find_crossings` (stare) zostało dla testu `t`.
- Izolatory sekcyjne: części w przewodzie i linie (7210, 7150, 5120, 7230, 7500) ze spadkiem liny/przewodu (spawn w `section_insulator`
  – obrót o oś Y modelu, Y poziomo), linki V z uszu też.
- Uszynienie / przewód wzmacniający na zwisie bramki: części obrócone o pełny skos dźwigara (`drop_beam_turn`, bez progu 2°), więc
  przesuw idzie wzdłuż dźwigara.
- Uszynienie / przewód wzmacniający na bramce (zwis albo noga) PRZYPIĘTE DO DŹWIGARA (użytkownik 16.11 22:41): `shift` uchwytu =
  odległość wzdłuż dźwigara od jego końca przy słupie 0 (ściana słupa, `gantry_beam_ends`); 0 = samo: 1 m od skraju bliższego
  POPRZEDNIEMU słupowi sekcji (pierwszy w sekcji – od słupu 0); zakres 1 m … długość − 1 m (`earthing_beam_spot`, `kBeamEndMargin`).
  Uwaga: dawne `shift` (względem zwisu, ±5 m) znaczy teraz co innego – sprawdzić pliki z przesuniętymi uchwytami na bramkach.
  Edytor: suwak „Wzdłuż dźwigara” w zakresie dźwigara + „Wg poprzedniego słupu” (wraca do domyślnego); API `catenary_earthing_beam`.
  Test `te` 6a9 (skośny dźwigar). `lang\editor_pl.po` na G: + 1 wpis (md5 74f1f8460072dabbb9fb4cd6f7af9842).
- NASTĘPNE: zwisy przesuwane w edytorze nie trzymają się osi dźwigara (użytkownik: „wyznaczają środek dźwigara tylko przy
  wstawieniu, potem jadą lokalną osią”) – do zbadania po sprawdzeniu powyższego.
- Zasilanie – plan zaakceptowany 16.11: podstacje (zasilacz + model, w edytorze), odłączniki sekcyjne na słupach (karta 0641) ze
  stanem otwarty/zamknięty, odgromniki – sam model. Marzenie użytkownika („opus magnum”): wyjść z kabiny, podejść do słupa
  i wyłączyć prąd odłącznikiem (też pod przyszły multiplayer). Użytkownik sprawdzi 17.11, czy zasilacze za izolatorami działają.

**Pył – wydajność (16.11 21:30):** użytkownik: „efekt przedni, ale chyba wpierdala trochę klatek – jak sieć schodzi z widoku, jest
szybciej”. Nie wiadomo, czy to pył, czy sama geometria sieci – test: `strength 0` w `data\traction_dust.txt` (restart, bez
kompilacji). Na razie w dust.glsl (ogl46 i vk14) drobniejsze oktawy szumu wygaszane z odległością i dalej w ogóle nie liczone:
0,25 m – 25…45 m, 1 m – 90…160 m (`DUST_FINE_FADE`, `DUST_MEDIUM_FADE`); przy `contrast 0` szum pomijany. Skompilowane glslangiem
(ogl46 -G, vk14 -V), wgrane na G: (md5 9f24618107e1b376a4888e91c3f07351, LF). Następny krok, jeśli dalej za wolno: szum z małej
tekstury 3D (jeden odczyt zamiast 8–24 haszy).

## START TUTAJ – 2026-11-16 02:00 – zrzutka na nowy czat

**Jak pracujemy (bez zmian):** commit prosto na `siec-gl46` → push → merge do `wszystko-gl46` → push (płytki klon, fetch z refspec
`+refs/heads/wszystko-gl46:refs/remotes/origin/wszystko-gl46`). Commity jako `Claude <noreply@anthropic.com>` + Co-Authored-By, notatki
w tym samym commicie co kod. Dane na `G:\Maszyna2510\data\` i `lang\editor_pl.po` (CRLF; przed zapisem porównać z repo, po zapisie md5).
Testy: `sh tests/catenary/build.sh`, potem `tests/catenary/{te,tsc,tk} tests/catenary/data/` i `tests/catenary/tc` – uruchamiać z
katalogu repo (z argumentem katalogu danych, inaczej wywrotka „construction from null”). Składnia plików exe: skrypt `-fsyntax-only`
(niżej, 25.10) – w nowym kontenerze: `git submodule update --init --depth 1 ref/glm ref/glfw ref/json`, include'y `-Iref/openal/include
-Iref/glad/include -Iref/glm -Iref/glfw/include -Iref/json/include -Iglobal_include` i katalogi źródeł BEZ `-Iwidgets` (psuje <istream>).
Nazwa exe na G: (`eu07-x64_…_4f6a0df3-dirty`) nie mówi, z jakiego kodu jest build – sprawdzać po logu (jakie modele się ładują).

**Stan na koniec 16.11 (wszystko wypchnięte; w exe NIESPRAWDZONE od 01:47, użytkownik musi zrobić pull i przebudować):**
- Przewód wzmacniający (AFL95/185/240) – szczegóły w sekcji niżej („16.11 noc”). Ostatnie poprawki: tyły 6130-00 przy 4910–4940,
  tekstura uszynienia dla 49xx/4950/0301, na nogach bramek (3112 itd.) 4950 na dźwigarze nad nogą, 6132/4950 bez obrotu o 90°
  („Obróć” w edytorze), uszynienie bez przyłącza 13-0885 na słupach z kotwieniem końca sekcji.
- Izolatory sekcyjne: ceramiczny = tylko modele 7230-01 + 7210-01 + linki w „V” (użytkownik: nic więcej); żywiczny 7500 + 7150-01
  z 2× 5120-01 w linie (karta 43-0439); przęsło nie rysuje przewodów i liny w miejscu izolatora (dopisek `gap`), izolator liny
  na linie policzonej wg typu sieci.

**Użytkownik 16.11 02:04 po przebudowie: „działa wszystko” – punkty niżej obejrzane w exe, uwag brak (szczegóły, jeśli się pojawią, w nowym czacie).**

**Było do sprawdzenia w exe:**
1. Izolator sekcyjny ceramiczny i żywiczny: czy przewody/lina są wycięte w dobrym miejscu, czy 7210/7150 siedzą na linie, kierunek
   modeli 7230/7210 (zero od strony podwieszenia „after”), linki V.
2. Przewód wzmacniający: strona i wysokość 49xx, 0301 pod `eye`, kotwienie 23-0419 (kierunek 4710/7210), 4950 na dźwigarze nad nogą
   i na zwisach (domyślne miejsce nad osią nogi – do oceny), tyły 6130-00.
3. Log nie powinien już sypać co klatkę „pole 3112 takes no feeder arm”.

**Otwarte / na później:** ogranicznik niskonapięciowy (brak modelu; przewód od 5180-07 na kotwieniu uszynienia do niego);
połączenia przewodu wzmacniającego z siecią (karty 57/94A/96/97B) i jego wpływ na prądy; izolator 2065/7230 – iskrzenie > 40 km/h,
łamanie pantografu > 50 km/h (75%); 7510 (karta 0440) – brak modelu; izolator żywiczny w sieciach z dwiema linami nośnymi (32, 35) –
na razie tylko górna; słupy 1601/1602/1604/1605/1711 dla 49xx – dojdą z modelami (słowo `feeder` w traction_supports.txt).

## START TUTAJ – 2026-11-16 noc – przewód wzmacniający, stary izolator sekcyjny wg 23-0436

**Zrobione 16.11 w nocy (testy te/tsc/tc/tk OK, składnia plików exe OK, w exe NIESPRAWDZONE):**
- Przewód wzmacniający = sekcje uszynienia z innym przewodem: wpis `node … earthing line AFL95 from <słup> to <słup> [start/end anchor]
  [holder <słup> feeder_arm <nazwa> new away raise <m> shift <m>] endearthing`. Linie w traction_supports.txt: `earthing_line AFL95 /
  AFL185 / AFL240 feeder` z `arms` (4910 domyślny, 4920, 4930, 4940, ESN-2141, ESN-2510, ESN-2635A), `insulator 0301-05/07/09 wire Z`,
  `insulator_new 0301-051/071/091` (użytkownik: „1” na końcu = to samo na nowych izolatorach), `gantry_arm 4950-01` (na zwisach bramek,
  ułożony jak 6132 – NA OKO), `chain anchor` = karta 23-0419 starego Kolprojektu (kolprojekt1.pdf s. 157): 4450-1, 4710-1, 7210-1
  (= ESN-2025, model esn_2025), 4420-1, 5180-07 (5180-04 dla AFL95 – modelu brak), przegub 4450 w uchwytach 0403 jak w uszynieniu.
  Końcówka 5630 i taśma – bez modeli. Brak `plain` / `split` (na kartach nie ma) – w edytorze koniec „na wysięgniku” albo 23-0419.
- Wysięgnik na słupie: płyta tuż pod wierzchem słupa (top − plate), domyślnie OD TORU (`away` = do toru; użytkownik 16.11),
  regulacja wysokości w dół. Wykonanie 49xx wg głębokości słupa jak 6130 (-02 do 0,223, -01 do 0,263); ESN-2141/2510 wg `width`
  słupa (profil ceownika, wpisy `profile`), ESN-2635A (ŻK) dopuszczony do 0,40 – tylko ręcznie. Słup musi mieć słowo `feeder`
  (dopisane do wszystkich słupów z 6130 i do 1701 – użytkownik: „właściwe” słupy 1601/1602 (-01) i 1604/1605/1701/1711 (-02) dojdą
  z modelami, na innych tylko gdy pasuje wymiarem). Uchwyt 0301 zawieszony w `eye` wysięgnika, przewód w jego `wire`.
- Tekstura: 49xx, 4950 i 0301 na teksturze uszynienia (użytkownik 16.11) – `skin uszynienia` we wpisach 49xx/ESN, 4950 i 0301 biorą ją z 6130.
- Przyjęte przez użytkownika (16.11: „spoko”): AFL-6 95/185/240 średnica 13,5/19,0/21,8 mm, masa 0,382/0,755/0,964 kg/m, naciąg 400 daN; brak
  przyłączy do sieci (57/94A/96/97B) – przewód wzmacniający nie zmienia jeszcze prądów.
- Kod: `earthing.line`, `earthing_holder.feeder_arm/fresh`, `earthing_line.feeder/arms/insulator*/description`, `earthing_arm.profiles`,
  `cantilever_pole.feeder`; 4910–4940 z tyłem 6130-00 jak w uszynieniu (użytkownik 16.11); `earthing_place_of(…, Line)` – przewód sekcji (`earthing_line_of`) zamiast pierwszego z danych (też lina,
  zwis, zawinięcia w zaciskach). Następna sekcja i partner punktu izolującego – tylko z tym samym przewodem. Test `te` 6a7.
- Edytor (zakładka Uszynienie): wybór „Przewód” (uszynienie / AFL…) dla nowego odcinka, końce 23-0419; klik słupa pokazuje WSZYSTKIE
  sekcje przez niego (`catenary_earthings_of`) – przy przewodzie wzmacniającym: wysięgnik z listy, „Nowy izolator”, „Do toru”, wysokość;
  na zwisie bramki: wzdłuż dźwigara + „Nowy izolator”. Lista sekcji: dopisek „wzmacniający <przewód>”, końce brak / 23-0419.
- Stary izolator sekcyjny (`ceramic`) wg karty 23-0436 (kolprojekt1.pdf s. 163; ESN-106 przeniesione do starego Kolprojektu):
  modele użytkownika 16.11 `7230-01` w przewodzie jezdnym (zero na końcu, `wire` 1,00 m w +X, `eye_1/2` i `eye_3/4` – pary uszu) i
  `7210-01` w linie nośnej (`wire` 1,10 m w +X, `eye_1` / `eye_2` pod izolatorem); oba z zerem od strony podwieszenia „after”.
  Linki L10 w „V”: para uszu 7230 do ucha 7210 nad nią. Użytkownik: „tyle wystarczy + linki, nic więcej nie trzeba dokładać” – bez
  łączników 6513, zacisków 5120 i płóz (są w modelach albo zbędne). esn_2025 zostaje osobnym wariantem pod kotwienia i nietypowe
  przewody (m.in. w łańcuchu 23-0419).
- G: `data\traction_supports.txt` (md5 cf15e024dbbf17cb698e44bac46d4d93 po tyłach 6130-00 do 49xx) i `lang\editor_pl.po` (d2b9759c7732badc74ba894137276b2b, wersja z G: + 12 wpisów).

- Izolatory sekcyjne (16.11 ~02:00): przęsło z izolatorem dostaje dopisek `gap contact <od> <do> gap messenger <od> <do>` (w planie od
  pierwszego końca przęsła) – `catenary_span_gaps` wycina przewody jezdne i linę nośną w miejscu izolatora razem z wieszakami i ich
  uchwytami (linie i bryły; starsze exe dopisek pomijają). Lina nośna przy izolatorze z przęsła policzonego wg typu sieci
  (`catenary_span_point`), nie z paraboli – izolator liny siedzi na rysowanej linie (bez typu sieci dalej parabola). Żywiczny wg karty
  43-0439 („z- KATALOG 1 -z.pdf” s. 101): w linie nośnej 7150-01 z zaciskami 5120-01 po obu stronach (5120-6/-7; przerwa w linie
  0,8324 + 2×0,058); sieci z dwiema linami (32, 35) – na razie izolator tylko w górnej. 7510 (karta 0440) – modelu brak, pominięty.
  Ceramiczny: 7230 1,00 m, 7210 1,10 m. W logu użytkownika z 01:47 ładował się jeszcze esn_2025 przy izolatorze – exe sprzed
  commita z 7210 (po pull przebudować).
- Bramki (użytkownik 16.11): 6132 i 4950 na dźwigarze BEZ obrotu o 90° (był zły) – ułożone jak 6840, wysięgnik wzdłuż dźwigara,
  „Obróć” (`away`) przekłada na drugą stronę. Przewód wzmacniający przez nogę bramki (słup `gantry`, np. 3112 – noga nie ma mocowania
  pod wzmacniający): 4950 na dźwigarze nad nogą, zero = spód dźwigara tej bramki (mast_low/high, jak zero zwisu) + 0,90, przesuw
  wzdłuż dźwigara (`shift`, domyślnie nad osią nogi – do obejrzenia). Edytor: suwak „Wzdłuż dźwigara” + „Obróć” także dla nóg bramek.
- Uszynienie: na słupie z kotwieniem końca sekcji (13-0491 / 13-0492) nie ma już przyłącza 13-0885 do słupa (użytkownik 16.11) –
  w terenie przewód idzie dalej z zacisku końcowego do ogranicznika niskonapięciowego. Ogranicznika (modelu) jeszcze nie ma – na razie
  nic nie rysujemy; po modelu: przewód od zacisku 5180-07 do ogranicznika (miejsce wg Iet-106, niżej w notatkach).

**Do zrobienia:** obejrzeć w exe (strona wysięgnika, wysokość, izolator 0301 pod eye, kotwienie 23-0419 – kierunek 4710/7210, 4950 na
bramce); modele 7230-01, 6513, 6514, 5120-05; połączenia z siecią (57/94A/96/97B); izolator 2065 – iskrzenie > 40 km/h, łamanie
pantografu > 50 km/h (punkt 2 niżej, niezrobione).

## START TUTAJ – 2026-11-16 – nowe modele uszynienia i przewodu wzmacniającego

**Zrobione 16.11 (testy te/tc OK, w exe NIESPRAWDZONE):**
- Wysięgnik uszyniający 6130: wysięgnik jest teraz w jednym modelu z mocowaniem (`6130-01/02/03`, osobnego `6130` już nie ma) –
  `earthing_arm` ma opcjonalne `body` (osobny wysięgnik); bez niego stawiane są tylko mocowanie i tył. Śruby: -01 do Y 0,253, -02 0,273, -03 0,293
  (jak dotąd, po poprawce użytkownika 16.11) → `mount 6130-01 0.223 / 6130-02 0.243 / 6130-03 0.263`.
  Punkt liny (0, −0,7962, 0,7496) – wysięgnik podniesiony o 10 cm wg karty. Tył `6130-00` w modelu już obrócony (płyta w +Y, tak
  jak siedzi na tylnej ścianie) – kod go nie obraca. Wykonania 6130-04/05 są dla słupów ETG (strunobetonowych) – słupów ETG
  w danych jeszcze nie ma, nie wpisane.
- Tekstura: WSZYSTKIE części wysięgnika (mocowanie, tył) biorą teksturę z wpisu: `skin uszynienia skin_default uszynienia_used`
  („siec” w nazwie tekstury osprzętu → „uszynienia”, dopisek zużycia zostaje). Uchwyt 6120 dalej na osprzęcie.
- Tekstury uszynienia posortowane na G: na wzór 161x/lpn: `textures/siec_trakcyjna/uszynienia_{new,used,old,extreme}.tga` + `.mat`,
  `normals/uszynienia_<zużycie>_normal|_specgloss`, AO pominięte. Stare podfoldery new/used/old/extreme – do usunięcia przez użytkownika.
- `G:\Maszyna2510\data\traction_supports.txt` wgrany (CRLF, md5 5e93aabc6690bf873978b43b8f3fe4a5 po 6131/6132 i drop 0), lang/editor_pl.po z G: + 2 nowe wpisy (G: ma wpisy spoza tej gałęzi – NIE nadpisywać wersją z repo).

**Zrobione 16.11 w nocy (testy te OK, w exe NIESPRAWDZONE):**
- 6131 = ten sam wysięgnik co 6130, tylko dłuższy: wpis `earthing_arm 6131` (lina Y −1,3151), 6130 ma `long 6131`; w uchwycie
  słowo `long` (edytor: „Długi (6131)” przy wysięgniku). 
- 6132-01 na dźwigarach bramek: `gantry_arm 6132-01 drop 0.0 wire 0 −1.1319 0.7776` w `earthing_line`; na zwisie bramki `arm`
  uchwytu stawia 6132 zamiast 6840 (edytor: „Wysięgnik 6132”; oba do wyboru). Zero na wysokości zera 6840 (+0,90 od mocowania
  zwisu – użytkownik 16.11), obrót 90° – wysięgnik wzdłuż toru (−X układu zwisu, kierunek NA OKO) – do obejrzenia w exe.
- Izolatory sekcyjne z modelami zamiast brył: `resin` → 7500-01 / 7500-02 wg liczby przewodów jezdnych typu sieci, `ceramic` → stary
  ESN-106A: `esn_2065` (WYMIARY NA OKO w kodzie: długość 1,30, uszy X −0,20/−1,10, Y ±0,10, Z 0,35 – po eksporcie modelu przepisać
  z jego punktów `wire`/`eye_1..4`; stałe kSection* w catenary_scene.cpp), w linie nośnej `esn_2025` w łącznikach 2063 (bryła
  zastępcza 0,30 m – modelu brak) z zaciskami klinowymi `5120-01` (zamiast 2027, użytkownik 16.11). Linki podwieszające w „V” z par
  uszu do liny (Cu 10). Nad 7500 izolator w linie nośnej nadal bryłą zastępczą (nie wiadomo, jaki model). 2066 (płozy) – modelu brak.
  Części przęsła trzymane w `scene_chain::span_parts` (stawiane od nowa z przęsłem).

**DO ZROBIENIA (ustalenia 16.11):**
1. Przewód wzmacniający – „analogicznie do uszynienia”, NA OKO z papierów (ESN-98, 2141, 2259, 2338A, 2510, 2635A, 2363A, 57, 61,
   94A, 96, 97B; notatki w KATALOG_ESN.md). Propozycja: rodzaj liny w tym samym mechanizmie co uszynienie (sekcje od słupa do słupa,
   uchwyty na słupach), jedna zakładka edytora „Przewody na słupach” z wyborem: uszynienie / wzmacniający / (później LPN).
   Wysięgniki: 4910/4920 (eye Z −0,05; krótki/długi), 4930/4940 (eye Z 0,85 – esowe), wykonania: -01 słupy 1601, 1602; -02 słupy
   1604, 1605, 1901 (półbramki), 1711 (karta, użytkownik 16.11); słupy 150x analogicznie. 4950-01 na dźwigar bramki (jak 6132).
   Stara norma: ESN-2141-<profil ceownika 12..20>, ESN-2510-<12..18> (długi), ESN-2635A (ŻK) – końcówka nazwy = ceownik słupa,
   na który siadają, bez regulacji (dobór wg profilu słupa, nie wg głębokości). Uchwyt na `eye`: izolator obrotowy
   0301-05/051/07/071/09/091 (punkt `wire`). Przewody AFL95/185/240. W przyszłości przewód wzmacniający może zmniejszać opór sekcji
   (połączony równolegle z siecią na końcach – 57/94A, 61/96/97B).
2. Stary izolator 2065: przejazd > 40 km/h – mocne iskrzenie; > 50 km/h – 75% szans na złamanie pantografu (ew. zerwanie sieci,
   jeśli kiedyś będzie). Iskrzenie: catenary_arcing (przejazd przez izolator sekcyjny jest już obsługiwany).
3. Modele do zrobienia przez użytkownika: 2063, 2066, eksport esn_2065.

**Nowe modele w `components` (16.11), jeszcze NIEPODPIĘTE w exe:**
- `6130-00` pasuje do wszystkich poza ESN-*, 4950 i 6132-01 (użytkownik). 6131 i 6132 – podpięte (wyżej).
- Wysięgniki przewodu wzmacniającego (punkt `eye` = zaczep uchwytu 0301): `4910-01/02`, `4920-01/02` (eye Z −0,05; Y −0,785 /
  −1,785), `4930-01/02`, `4940-01/02` (eye Z 0,8526; Y −1,335 / −1,634), `4950-01` (płyta ±0,33, własny tył; eye −1,1255 / 0,8807),
  -01 śruby do Y 0,293, -02 do 0,253 (dwa warianty – tak ma być, użytkownik 16.11); stara norma: `ESN-2141-12..20` (eye −0,5633 /
  −0,0526, wg profilu ceownika słupa), `ESN-2510-12..18` (eye −1,8355), `ESN-2635A` (słup ŻK, eye −0,5783). Uchwyty przewodu na
  izolatorze obrotowym `0301-05/051/07/071/09/091` (zero u góry, w zaczepie; model w dół do −0,56…−0,73, punkt `wire` dodany przez
  użytkownika 16.11: Z −0,52 dla -05/-07, −0,64 dla -051/-071, −0,56 dla -09, −0,68 dla -091). Przewodu wzmacniającego w kodzie nie ma w ogóle – do zaprojektowania.
  Pozostałe wykonania z ESN-98 (bramki, słupy kratowe, ES/EST) użytkownik odpuścił – brak starych bramek i rysunków.
- `7500-01` (1 przewód jezdny) i `7500-02` (2 przewody) – izolatory sekcyjne: zero na jednym końcu, `wire` na drugim (X −2,906),
  `eye_1..4` (X −0,82 / −2,07, Y ±0,17 w -01, ±0,203 w -02, Z 0,0825) – zaczepy linek podwieszających do liny nośnej (karta katalogowa). Stary izolator
  sekcyjny: ESN-106A (lina nośna przerwana izolatorem ESN-2025 w łącznikach 2063 z zaciskami 2027/70-BN; pod nim 2065-N, drut
  przerwany zaciskami 2034-BN, ślizgi TS-2068 w uchwytach 2067-N, płozy 2066-BN; dwa wieszaki V z linki Cu 10 mm² 1,4 m z jarzm
  2011-BN). Kart 2065/2067/2068 brak – użytkownik modeluje 2065 z rysunku 106A. Nigdzie niepodpięte.
- Stary katalog ESN (skany sprzed Kolprojektu 1973): spis i notatki w `KATALOG_ESN_SPIS.md` i `KATALOG_ESN.md` (ten folder).

## START TUTAJ – 2026-11-15 – pył na słupach i osprzęcie (shader)

**Zrobione 15.11 (w exe NIESPRAWDZONE, skompilowane tylko shadery – glslang, ogl46 i vk14 – i testy te/tsc):** brązowo-miedziany pył
i ogólny brud nakładany shaderem `mat_normalmap_specgloss` według położenia w świecie, żeby słup i przykręcone do niego mocowania
łapały jedną, ciągłą warstwę (rdze i inne lokalne zabrudzenia zostają w teksturach). Na razie tylko słupy i sieć.
- Ile pyłu: ułożenie powierzchni (normalna w świecie: góra 1, pion `side`, spód `bottom`) × profil wysokości nad główką szyny słupa
  części (fundament poniżej zera najbardziej – użytkownik 15.11) × plamy z okresowego szumu 3D w świecie (komórki 4 / 1 / 0,25 m,
  okres 4096 m; kamera zawinięta do okresu, więc bez skoków). Pył: kolor, mniej połysku, metalu i odbicia.
- Wysokość szyny: gradient po wysokości bezwzględnej odpadł (różnice wysokości torów na scenerii). Część zna zero swojego słupa:
  `catenary_part_rail()` (catenary_scene_objects.cpp, atrapa w mock_objects.cpp) wpisuje `TAnimModel::m_dustrail` przy stawianiu:
  podwieszenie – `pole` wpisu (zwis bramki i wpis bez słupa – najbliższy słup w 3 m, `rail_near()`), kotwienie – jego słup
  (też cudzy), bramka, kotwienie środkowe, uszynienie – najbliższy słup. Do shadera idzie BEZ nowych buforów: rekord egzemplarza
  ma wolne `rotationscale[].w` – [0].w wysokość szyny względem zera egzemplarza, [1].w = 1; `Render_Instanced()` (scenewalk.cpp)
  i `instance_cull.comp` zerują w przed mnożeniem i wpisują do dolnego wiersza macierzy (`[0][3]` szyna względem kamery, `[1][3]` 1);
  `effective_modelview()` w common.glsl zeruje je przed użyciem, `instance_dust_rail()` je czyta → `f_dust_rail` (location 22).
  Rysowane osobno (nieinstancjonowane) nie mają szyny – dostają stałą wysokość `no_rail` (użytkownik: w sieci takich nie ma).
- `param_dust` w .mat (param[2].x): nie podany (0) – części sieci (mają szynę) 1, reszta nic; dodatni – mnożnik dla czegokolwiek;
  ujemny – wyłączony. Ustawienia: `data/traction_dust.txt` (kolor #6B4A36, siła, side/bottom, plamistość, połysk/metal/odbicie,
  profil 8 punktów, no_rail) – czytany raz, `world/catenary_dust.cpp`, do bloku sceny `dust_*` (gl/ubo.h, rozmiar +128 B) przy
  przebiegu koloru obu rendererów. Wartości profilu i koloru wstępne – do dostrojenia przez użytkownika.
- Do sprawdzenia w exe: czy plamy idą ciągle ze słupa na mocowanie, profil (fundament / dół / przy drucie), czy nic się nie rozjechało
  w instancjonowaniu (cienie, depth prepass, odbicia RT). NIE wiadomo, gdzie mają zero słupy 1701/1711, 150x i 160x (fundamenty
  wylewane) – jeśli nie na główce szyny, profil się przesunie.

## START TUTAJ – 2026-11-09 01:15 – zrzutka na nowy czat

**Jak pracujemy (bez zmian):** wszystko z sieci commitem prosto na `siec-gl46` → push → merge do `wszystko-gl46` → push (płytki klon:
fetch z refspec `+refs/heads/wszystko-gl46:refs/remotes/origin/wszystko-gl46`). Commity i merge jako `Claude <noreply@anthropic.com>`
z dopiskiem Co-Authored-By (użytkownik 08.11: od teraz tak; wcześniejszego merge `8c89b82` pod jego mailem NIE przepisywać). Notatki
w tym samym commicie co kod. Dane na `G:\Maszyna2510\data\`, tłumaczenia `G:\Maszyna2510\lang\editor_pl.po` – CRLF, przed zapisem
porównać kopię z dysku z repo (`tr -d '\r'` + diff), po zapisie md5. Testy: `sh tests/catenary/build.sh` (ostatni krok `ta` pada na
brak ref/glm – stare, nieistotne), uruchamiać z `tests/catenary/data`. Plik użytkownika do odtwarzania: `G:\Maszyna2510\scenery\l61\siec\
l61_siec_nowa.scm` (sceneria `lk61_dev.scn`, dyrektywa `catenary`) – wczytanie przez atrapy jak w test_editor (Global, ErrorLog, WriteLog).
Przy wczytywaniu NIE przebudowywać / nie usuwać przęseł (wywrotka exe 09.11 00:47 – patrz niżej).

**Stan na koniec dnia (użytkownik 01:13: „działa”, w exe sprawdzone tylko wczytanie bez wywrotki):**
- Wysięgnik uszyniający 6130 (karta 0806): modele 6130 (tekstura lpn), 6130-00 (tył, obrót 180°), 6130-01/02/03 (mocowania wg głębokości
  słupa na wysokości śrub: max 0,223 / 0,243 / 0,263). Wysięgnik w modelu 10 cm za niski wg karty (lina 0,90 od czoła, ~0,77 nad
  mocowaniem; model: 0,80 / 0,65) – użytkownik poprawi model, wtedy `wire` we wpisie `earthing_arm`.
- Tekstury: modele 6120/6130/osprzęt z mapą -1; wysięgnik 6130 bierze `lpn_<zużycie>` (siec_X → lpn_X, sama `siec` → `lpn_used`).
  Tekstury lpn przeniesione na wzór 161x: `siec_trakcyjna/lpn_{new,used,old,extreme}.tga/.mat`, `normals/lpn_<zużycie>_normal|_specgloss`
  (stare podfoldery new/used/old/extreme do usunięcia przez użytkownika).
- Uszynienie grupowe = sekcje: `earthing from <słup> to <słup> start/end anchor|plain|split [holder …]` – trasa po przęsłach łańcuchów
  (wstawiony słup sam wchodzi), końce 13-0491/0492 (4430 w uchwytach kotwienia stałego 0403 wg typu słupu; 6130 na słupie końcowym →
  kotwienie na końcu wysięgnika), 13-0493 punkt izolujący między sekcjami, 5180-07 z prowadzeniem liny (wire_1..3), lina AFL 120 z naciągu
  200 daN, przyłącza 13-0885 łukiem do wierzchu słupa na każdym słupie (wyłączane `nojumper`), 6840 na zwisach bramek w trasie (`shift`).
  Ustawienia słupa w `holder`: `arm`, `away`, `raise`, `shift`, `nojumper`. Dane: `earthing_line` i `earthing_arm` w traction_supports.txt.
- Edytor (zakładka Uszynienie): „Uszynienie wzdłuż szlaku” (klik pierwszy i ostatni słup → podział na ~3 km), lista sekcji (granica o słup,
  połącz, podziel, rodzaje końców, ostrzeżenie > 3,5 km), klik słupa → jego sekcja i uchwyt. W exe NIESPRAWDZONE (czy zwykły klik
  zaznacza słup na tej zakładce, generator, przesuwanie granic).

**Na jutro / otwarte (kolejność do ustalenia z użytkownikiem):**
1. Obejrzeć w exe: uchwyty 6120/6130, kotwienia z uchwytami 5100/4520 (szerokość: `width` słupa, dwuteowniki – głębokość 0,20; czy trafiają
   w słup), lina i zwis, przyłącza (kształt łuku `jumper along 0.15 rise 0.25`), punkt izolujący, 6840 na zwisach.
2. 6120-08 (tył przy dwuteownikach): płyta w −Y, śruby do +0,293 – stawiany bez obrotu, możliwe że sterczy do tyłu; użytkownik sprawdzi w exe.
3. 6840 na bramce, przez której zwisy trasa nie idzie – użytkownik: „trzeba ręcznie dokładać i podłączać do reszty”; zrobione tylko
   automatycznie na zwisach w trasie – dopytać, jak to wygląda na stacji, ewentualnie wstawianie klikiem w dźwigar.
4. 6130 na bramki – ze starego Kolprojektu (karta do znalezienia przez użytkownika).
5. Granica sekcji w terenie: 0493 czy dwa 0491 – użytkownik nie wie (oba w edytorze, domyślnie 0493).
6. Ograniczniki niskonapięciowe (Iet-106: końce sekcji, ≥ 3 m, najdalej 3. konstrukcja, na przemian do szyn) – brak modeli; modele
   zacisku 5630-8 i końcówki 6160-8 przyłącza – brak.
7. 5180-07: użytkownik pisał o 4 punktach wire, w modelu są 3 – sprawdzić eksport.
8. Betony i stare 150x/160x: inne wysięgniki, „przewód wzmacniający” – nie wiadomo, czy to to samo; na razie bez uszynienia.
9. Kolorowanie sekcji w widoku (Widok → Sieć trakcyjna) – nie ma. Lista sekcji liczy trasy co klatkę (O(n²) Dijkstra) – przy 30+ sekcjach
   może zwalniać edytor, do zbuforowania.

## 2026-11-09 noc – sekcje uszynienia grupowego (szczegóły)

**Papiery (przejrzane 09.11):** tom 2 (`z- KATALOG 2 -z.pdf`) s. 90–94 dział 0800: 13-0805 (uchwyt 6120 na wspornikach, wyk. 1 1611
C120–160, 2 C160–200, 4 bramki/przestrzenne, 7 słup 1665), 13-0806 (wysięgnik 6130: wyk. 1 1611 i 1665-1/2 → 6130-1, wyk. 2 1665-3 →
6130-2, wyk. 3 1665-4 → 6130-3; lina 900 od czoła, ~130 pod górą wysięgnika wys. 900 – czyli ~0,77 nad mocowaniem; ręczne dopiski: 1611-5
wyk. 2 ze śrubą M16×260, 1611-17/1611-7 rozstaw otworów +10 mm), 13-0807 (6840 na dźwigarze), s. 112 13-0885 przyłącza (linka 9822-7
1–3 m, zacisk 5630-8 na linie, końcówka 6160-8 na konstrukcji). Przewód: AFL 120 (wszędzie na kartach), linki do konstrukcji ≥ 95 AFL.
Tom 1 s. 139–141: 13-0491 kotwienie z izolacją (4430-1, 7150-1, 4720-1, 4420-1, 5180-7 + 9915-1 0,70 m), 13-0492 bez izolacji,
13-0493 punkt izolujący (5180-7, 7150-1, 5180-7). Iet-106 (PLK): sekcja ok. 3 km (±0,5), co najmniej 2 obwody torowe; ograniczniki
niskonapięciowe na końcach sekcji ≥ 3 m nad główką, najdalej na 3. konstrukcji od końca, na przemian do szyn, nie na słupie granicznym,
cudzych na słupie nie montować; rezystancja sekcji ≤ 2 Ω. Naciągu ani zwisu nigdzie nie ma.
Betony i stare 150x/160x mają inne wysięgniki („przewód wzmacniający” – użytkownik nie wie, czy to to samo) – na razie bez uszynienia.

**Zrobione 09.11 (w exe NIESPRAWDZONE):**
- Wpis sekcji: `earthing from <podw.> to <podw.> [start anchor|plain|split] [end ...] [holder ...] endearthing` – słupy pomiędzy liczy exe
  najkrótszą drogą po przęsłach łańcuchów pliku (graf słupów stawiających słup, `earthing_graph` / `earthing_route`), trasa w
  `scene_earthing.path` (przy składaniu). Zmiana łańcucha (add/update/remove) → `refresh_earthings(plik)`: sekcje, którym zmieniła
  się trasa, od nowa (wstawiony słup sam wchodzi). Po wczytaniu pliku – wszystkie sekcje od nowa (przed łańcuchami trasy nie ma).
  Stary zapis `poles …` dalej działa. Przenoszenie do innego pliku przemianowuje też from/to.
- Końce: `anchor` 13-0491 / `plain` 13-0492 – zamiast uchwytu łańcuch części od słupu (pół szerokości słupa od punktu liny w stronę
  sąsiedniego słupu sekcji, celuje w jego punkt liny), lina kończy się na końcu łańcucha; `split` 13-0493 – na środku przęsła do pierwszego
  słupu sekcji, która zaczyna się `split` na sąsiednim słupie (opuszczony o strzałkę zwisu), lina w dwóch kawałkach do łańcucha.
- Lina: wpis `earthing_line AFL120 diameter 0.0155 mass 0.494 tension 200 guide … chain anchor|plain|split … endearthing_line`
  w traction_supports.txt; zwis = m·g·L²/(8·H) (parabola), promień z średnicy. Średnica/masa jak przewód 120/20 (ZAŁOŻENIE),
  naciąg 200 daN (użytkownik 08.11). Części łańcuchów biegną w -X modelu jak w kotwieniach sieci; `~` = część odwrócona.
- 5180-07 (model 09.11): długość w łańcuchu do `wire_1` (0,14724), `guide` = wire_1..wire_3 – zawinięcie końca liny rysowane rurką
  (`scene_earthing.tails`). Użytkownik pisał o 4 punktach wire – w modelu są 3 (sprawdzić, czy czwarty nie wypadł przy eksporcie).
- Edytor (zakładka Uszynienie): „Uszynienie wzdłuż szlaku” – klik pierwszy i ostatni słup → trasa, długość sekcji (3000 m), końce
  odcinka (0492/0491), między sekcjami (0493 / 0491 na obu słupach) → „Utwórz sekcje” (cięcie przy słupach najbliższych równym
  odcinkom, min. 2 słupy). Lista sekcji: słupy, km, części, ostrzeżenie > 3,5 km, rodzaje końców, „Granica < / >” (o słup, razem
  z następną sekcją), „Połącz z następną”, „Podziel na pół”, „Usuń”. Klik słupa: jego sekcja i ustawienia uchwytu (6120/6130, od toru,
  wysokość). Stare klikanie słupów po kolei i „Wzdłuż łańcucha” usunięte.
- Test `te` 6a6 (dwie sekcje po 3 słupy, 0492 + 0493 + 0491, wstawienie słupa do łańcucha).

**Wywrotka exe 09.11 00:47 (naprawiona, w exe NIESPRAWDZONE):** po wczytaniu pliku z sekcją (`l61_siec_nowa.scm`, log kończył się na
„63 spans of tension overlaps ... parallel”) – `refresh_earthings(…, true)` po łańcuchach pliku przebudowywał przęsła w trakcie
wczytywania (catenary_span_delete + create przed InitTraction; w atrapie 5 usuniętych przęseł). Teraz przy wczytaniu sekcje składane PRZED
przęsłami łańcuchów, trasa z łańcuchów pliku jeszcze niewczytanych (`PendingChains`) – przęsła powstają raz, od razu z liną.
Zasada: przy wczytywaniu nie usuwać / nie przebudowywać przęseł.

**Dalej 09.11 (00:15):** przyłącza 13-0885 rysowane na każdym słupie sekcji (linka-rurka od zacisku na linie 0,5 m od uchwytu w stronę
przęsła do końcówki na czole słupa 0,8 m pod liną, AFL 95 Ø13,5 – ZAŁOŻENIA, modeli 5630-8 / 6160-8 brak; 00:32 po zdjęciu
użytkownika przerobione: zacisk 0,15 m od uchwytu, łuk 0,25 m nad zacisk i w dół w wierzch słupa przy czole – `jumper along/rise`), wyłączane na słupie
(`holder <słup> nojumper`, w edytorze „Przyłącze 13-0885”). 6840: użytkownik – „trzeba ręcznie dokładać i podłączać do reszty”.
Zrobione tak: zwis bramki na trasie sekcji (trasa po łańcuchach idzie przez zwisy) dostaje uchwyt 6840-01 na górze dźwigara (zero zwisu
+ 0,90, punkt `line` 0,131), przesuwany wzdłuż dźwigara (`holder <zwis> shift <m>`, edytor „Wzdłuż dźwigara”); bez przyłącza.
Kotwienie końca sekcji (00:37, użytkownik): przegub 4430 w parze uchwytów jak w kotwieniu stałym sieci (`brackets 0403` w earthing_line
→ wpis brackets urządzenia 0403 w traction_tensioners.txt wg typu słupu), na ścianie słupa od strony przęsła (grubość = width słupa,
gdy brak – depth), w osi słupa, na wysokości liny; uchwytu 6120 na słupie końcowym nie ma. Wysięgnik 6130 wybrany na słupie końcowym –
wysięgnik stoi, kotwienie (od 4430) na jego końcu, bez uchwytów 5100. Test `te` 6a6.
NIE zrobione: 6840 na bramce, przez której zwisy trasa nie idzie (np. lina wzdłuż innego toru) – do ustalenia z użytkownikiem,
czy o to chodziło z „ręcznym dokładaniem”.

**Do zrobienia / pytania:** granica sekcji w terenie – 0493 czy dwa 0491 (użytkownik nie wie; oba w edytorze); ograniczniki (miejsca
z Iet-106, modeli brak); przyłącza 0885 (użytkownik: „te linki od liny do słupa?” – do ustalenia, gdzie rysować); 6840 na bramkach
(trasa po łańcuchach nie zna jeszcze zwisów bramek jako słupów uszynienia); kolorowanie sekcji w widoku (Widok → Sieć trakcyjna) – nie ma.

## START TUTAJ – 2026-11-08 wieczór

**Wysięgnik przewodu uszyniającego 6130 (karta 0806) + ustawienia uchwytów uszynienia (w exe NIESPRAWDZONE):**
- Modele użytkownika (08.11): `6130` sam wysięgnik (tekstura `used\lpn`, LOD0–1, nie może być w jednym pliku z mocowaniem),
  `6130-00` tył mocowania (stawiany na tylnej ścianie, obrót 180°), `6130-01/02/03` mocowania (punkt `wire` 0 / −0,8 / 0,65,
  płyta X ±0,15 Z ±0,088, śruby na X ±0,11 kończą się w Y 0,253 / 0,273 / 0,293). Karta „burdel” – przymiarka do słupów:
  mocowanie wg głębokości słupa na wysokości śrub, koniec śruby ≥ głębokość + tył z nakrętką 0,025 + 0,005 → max głębokość
  0,223 / 0,243 / 0,263. Wpis `earthing_arm 6130 … endearthing_arm` w traction_supports.txt, słup bierze go kluczem
  `earthing_arm 6130` (dopisane do wszystkich z 6120: 161x i dwuteowniki 166x; betony nie). Wysięgnik w zerze i obrocie mocowania.
- Tekstury (08.11 23:17): wszystkie 5 modeli 6130 ma już mapę -1. Mocowania i tył biorą teksturę osprzętu (jak 6120), sam
  wysięgnik – `skin lpn` z wpisu: „siec” na początku nazwy tekstury osprzętu zamienione na „lpn”, dopisek zużycia zostaje
  (`siec_trakcyjna/siec` → `siec_trakcyjna/lpn`, `siec_trakcyjna/siec_used` → `siec_trakcyjna/lpn_used`). Tekstury lpn
  przeniesione 08.11 na wzór 161x: `siec_trakcyjna/lpn_{new,used,old,extreme}.tga` + `.mat`, normalki i specgloss w
  `normals/lpn_<zużycie>_normal|_specgloss`, bez AO (stare podfoldery new/used/old/extreme zostały – użytkownik usunie sam).
  Osprzęt `siec` nie ma jeszcze wariantów zużycia – przy samym `siec` wysięgnik bierze `lpn_used` (`skin_default`, użytkownik 08.11).
- Użytkownik 08.11: wysięgnik w modelu jest 10 cm za niski względem karty – poprawi model; wtedy poprawić `wire` (Z) we wpisie.
- Wpis uszynienia: `holder <podwieszenie> [arm] [away] [raise <m>]` za listą słupów (tylko słupy z ustawieniami ≠ domyślne).
  `away` – uchwyt / wysięgnik na tylnej ścianie, obrócony od toru (wszystkie części i punkt liny obrócone o 180° wokół osi słupa);
  `raise` – przesunięcie od wysokości domyślnej (mount_max + 0,075), ogranicznik: wierzch słupa − 0,02 (6120) / − plate (6130).
  Edytor: zakładka Uszynienie → „Uchwyty na słupach” (rodzaj, Od toru, Wysokość −3…+0,5 m, Domyślnie) + podgląd części / błędu.
  Test w `te` (6a4b). Nazwy słupów w `holder` przemianowywane razem z listą przy przenoszeniu do innego pliku.
- PYTANIE otwarte: `6120-08` (tył do dwuteowników) ma płytę w −Y i śruby do +0,293 – tak jak 6130-00, który wymaga obrotu 180°;
  stawiany jest bez obrotu. Sprawdzić w exe, czy nie wystaje do tyłu (jeśli tak – obracać jak 6130-00).

## START TUTAJ – 2026-11-07 po południu

**Zrobione 07.11 po południu:**
- Przełączniki Widok > Sieć trakcyjna zapisywane w ustawieniach edytora (`catenary_view name=0/1;…` w editorSettings; zmiana
  editorSettings.hpp – przebudowa ok. 20 plików). Odczyt przy pierwszym rysowaniu/menu, zapis przy każdej zmianie
  (`catenary_view_sync`). Nowy podgląd: dopisać pole w `catenary_view_flags` i nazwę w `kViewNames` – stare ustawienia go nie znają,
  więc startuje z domyślnej. W exe NIESPRAWDZONE.
- Generator `etap0/gen_cantilevers.py` znowu daje plik identyczny z `data/traction_cantilevers.txt` (po zdjęciu CR): ręczne dopiski
  (4490-01, `rules pulloff_drop`, `assembly brace`, odciągi 0311–0326) przeniesione do listy `EXTRA` na końcu generatora, wstawiane
  względem linii kotwic. Nowe rzeczy pisać w kodzie generatora, nie w pliku wynikowym. Generator pisze CRLF, plik w repo jest w LF.

**Decyzje 07.11:** walidacji peronowych NIE robimy („budujący odróżni sam”) – skreślone. Obrót od brakujących ciężarów
sprawdzany przez użytkownika na łańcuchach BEZ kotwienia środkowego – tam z założenia się nie liczy (ustalenie 31.10); czeka na
sprawdzenie na łańcuchu z kotwieniem środkowym.

**Skrzyżowania przewodów nad rozjazdami – ogranicznik 33-0561 (07.11, w exe NIESPRAWDZONE):** karta 0561 „połączenia mechaniczne
rozjazdu” (tom 1 `z- KATALOG 1 -z.pdf` s. 163): poz. 1 zacisk 5380-1 ×2 w odstępie ~1800, poz. 2/3 przewód jezdny 2,0 m (9871-1
wyk. 1 Djp 100, 9871-3 wyk. 2 Djp 150). 0331/0333 to ograniczniki na mosty i dziwne konstrukcje – nie to. Użytkownik: skrzyżowanie
jest wtedy, gdy przewody przęseł krzyżują się w planie z różnicą wysokości > 0 i < 3 cm (np. 5,40 / 5,41). Kod:
`catenary::find_crossings` + `build_crossing_limiter` (catenary_network), rysuje przęsło DOLNE w swoich bryłach
(`catenary_span_solid`), kandydatów podaje scena (`CatenaryCrossingCandidates` ← `crossing_candidates` w catenary_scene.cpp),
partnerzy odświeżani przy reload/create/delete przęsła. ZASTĘPCZE: zaciski 5380 jako prostopadłościany (klocki od użytkownika
wkrótce), oś odcinka nad dolnym przewodem o 3 cm + 2 promienie. Przy dwóch przewodach jezdnych osobny
ogranicznik na każdym dolnym przewodzie (użytkownik 07.11: „chyba” – niepewne). Test w `t`.
Na koniec (RKPD): 0568 uchwyty odległościowe przewodów na rozjeździe + karty podwieszeń RKPD w okolicy 0080 – „pierdolnięte
konstrukcje”, użytkownik nie wie, czy to się gdzieś stosuje.
Strony tomu 1 grupy 05xx od 0552: 161 0552 rozpórka przeciwwiatrowa wysięgnika rurowego, 162 0553 linowe zabezpieczenia
przeciwwiatrowe, 163 0561, 164 0565 dodatkowy przewód jezdny z podwieszeniem, 165 0567 prowadnice izolatora sekcyjnego, 166 0568,
167 0570 wieszaki stałe przewodzące, 168 0571 pojedyncze, 169 0572 podwójne, 170 0576 krótkie, 171 0577 ślizgowe, 172 0579 wieszak Y,
173 0587 podwieszenia Y (lina 120), 174 0588 (lina 150). (0570–0572 i 0579 z dopiskiem „2CS150 patrz karta zamian”.)

**Sieć 2C120-2C-1 (07.11 wieczór):** `data/traction_2C120-2C-1.txt` (kod 14) z DTR PLK 2024
(`E:\SYF\INNE\PDF\Katalog ESN\5._DOKUMENTACJA_TECHNICZNO-RUCHOWA_DLA_SIECI_TRAKCYJNEJ_TYPU__2C120-2C-1.pdf`, tekstowy PDF):
przęsło max 65 m, Y 14 m od przęseł ≥ 36 m („scalony układ lin nośnych” – dolna lina w Y), liny 1600 + 500 daN, przewody 2×700,
hk 1,70, zwis wstępny 0, odsuw 0,30 prosta / 0,40 łuki / 0,15 przęsła naprężenia, v max 140. W starym Kolprojekcie 13-0002
(kolprojekt1.pdf s. 11) jest też kod 11 2C120-2C (2×120 jezdne, 2×1589 / 2×953) – pliku nie robiono. ZAŁOŻENIA: 500 daN to lina
dolna (Y); tablica wieszaków 11, masa wieszaka, odstęp lin i y_junction_drop jak w -3/-4; kotwienia „as 35”. Layout `span 65 65`.
Wgrane na G: (md5 zgodne). Test w `t`.

**Sieć 2C120-2C (kod 11, 07.11 23:00):** `data/traction_2C120-2C.txt` wg Koroblowskiego (nowsze papiery mają pierwszeństwo –
zasada użytkownika): jezdne 2×Cu100 2×953, liny 2×Cu120 2×1588, przęsło 70 m (layout 70 70). ZAŁOŻENIA: Y 22 m / 14 m, wieszaki
i odstęp lin jak 2C120-2C-3 (ta sama sieć przed modernizacją); kotwienia „as 32”. Wgrane na G:, test w `t`.
**Zasada (użytkownik 07.11):** przy rozbieżnych źródłach brać nowsze papiery. LPN ze Strunobetu na razie niepotrzebny – brak modeli.

**Nowe PDF-y w `E:\SYF\INNE\PDF\Katalog ESN` (dorzucone 07.11, przejrzane):**
- `iLPNAFL6-70mm2-1.pdf` (Strunobet, 29 s., skany + tabele) – katalog podwieszeń LPN AFL6 do 70 mm² na słupach ETG/ETGw: ETG1/2/3
  (8,2 m) i ETGw (9,2 m) = przelotowy / krzyżowy-kotwienia środkowego / kotwowy; głowice 440×320, 505×365, 555×375; średnica
  przy podstawie 300/356/356, w wierzchołku 177/233/233 (w: 162/218/218), stożek −15 mm/m. DOKUMENTACJA DO LPN-ÓW.
- `4_TOM_V_.pdf` – Standardy Techniczne PLK tom V (elektroenergetyka nietrakcyjna, ≤ 250 km/h): wymagania LPN (3×AFL6, wspólne
  konstrukcje z siecią trakcyjną, strona prowadzenia), oświetlenie, uziemienia – tekstowy.
- `zal.-2-Projekt-Wykonawczy_Trakcja-i-LPN-Topola-Tarchaly_v2-1.pdf` – projekt wykonawczy 2025, linia 355 (st. Topola Osiedle,
  p.o. Tarchały Wielkie): sieć trakcyjna i LPN 3×AFL6-35, tekst + rysunki – przykład z życia (plany, zestawienia).
- `BN_79_9317_118.pdf` – BN-79/9317-18 konstrukcje mocujące do dźwigarów bramek (kotwienia przewodów), 4 odmiany do kątowników
  45/50/60/75 – skan, OCR słaby.
- `Koroblowski.pdf` – artykuł o sieci CMK 2C120-2C (kod 11): jezdne 2×Cu100 2×953 daN, liny 2×Cu120 2×1588 daN, przęsło 70 m,
  zwis wstępny 0(~1)‰; modernizacja do 2C120-2C-3 (jezdne 2×1059 daN, przęsła 65 m). Uwaga: 13-0002 (1978) podaje jezdne 2×120.
- `Prezentcja_seminarium_IK_marzec_2017.pdf` – problemy sieci typu ciężkiego (zdjęcia), `SKMet-2.pdf` – instrukcja utrzymania
  sieci SKM Trójmiasto (tekst: kotwienia, izolatory, wieszaki, tolerancje).
- Katalogi producentów osprzętu (zdjęcia/rysunki do modeli): `Katalog_A4_Belos_PKP_Web.pdf` (tekst), `osprzet-sieci-trakcji-
  kolejowej-STANMAR.pdf`, `Katalog-produktow-dla-PKP.pdf` (ZPRE), `Katalog_kolejowy_2025_kompresja.pdf` – bez warstwy tekstu.

## START TUTAJ – 2026-11-07 (najnowsze) – zrzutka na nowy czat

**Jak pracujemy (bez zmian):** wszystko z sieci commitem prosto na `siec-gl46` → push → merge do `wszystko-gl46` → push (płytki klon:
fetch z refspec `+refs/heads/wszystko-gl46:refs/remotes/origin/wszystko-gl46`). Notatki w tym samym commicie co kod. Dane na
`G:\Maszyna2510\data\`, tłumaczenia na `G:\Maszyna2510\lang\editor_pl.po` – w CRLF, zawsze z nowego folderu w outputs, przed
zapisem porównać kopię z dysku z repo (`tr -d '\r'` + diff), po zapisie md5. Testy: `sh tests/catenary/build.sh`, uruchamiać
z katalogiem danych (`tests/catenary/data`; `tt` – bez argumentu albo ze ścieżką zakończoną `/`) – 07.11 cały zestaw OK
(t, ts, tsc, tc, te, tk, tt). Składnię plików exe sprawdzać `g++ -fsyntax-only` z atrapami nagłówków (glm, GLFW, OpenAL w scratchpadzie).
Kod sieci na `siec-gl46` = na `wszystko-gl46` (różnią się tylko Track.cpp/.h – bujanie). ZADANIA.md bywa nieaktualne – przed
mówieniem „tego nie ma” sprawdzić w kodzie (użytkownik się wkurza).

**Zrobione 06–07.11 (w exe NIESPRAWDZONE, chyba że zaznaczono), opisy w docs/EDYTOR_ZMIANY.md:**
- Przęsło przebudowywane w miejscu (`catenary_span_reload`, pula banków brył) – suwaki kotwienia bez zbijania FPS (GL 4.6 kasował
  bufor całej sekcji przy każdym nowym przęśle).
- Linie GL_LINES przy Y: odświeżanie sąsiadów dwa przęsła dalej, z bliska tylko bryły.
- Izolatory wysięgnika tylko pasujące (teowniki 7010↔7110, 7020↔7120; rurowe 7100/7010/7020 w -01/-02/-25).
- Słup kotwowy: suwak -30…+30 m od osi toru (także 0), stopa na główce szyny (był wysoko, gdy ostatni słup był zwisem bramki).
- Shift+A: kotwienie końca łańcucha do stojącego słupa (same A i D – nie, pomyłki).
- Rodzina/karta wybrana ręcznie zostaje; „Karty dla” wg toru, ręczny wybór tylko dla jednego słupa.
- Menu Widok > Sieć trakcyjna: przełączniki wszystkich podglądów (na sesję, bez zapisu w ustawieniach).
- Dane: 311x offset 0.101 (C200), 312x width 0.240 – mocowania na nogach bramek palowych nie odstają.
- Wykonania pod liczbę przewodów jezdnych sieci: `arms 1|2` w `traction_catalog.txt` (948/948 zestawów opisanych; pary rozjazdowe
  tej samej długości – zawsze jeden jezdny), filtr w liście wykonań i w `pick_card(..., Contacts)`, uwaga + przyciski przy stojących.
  Pivoty `wire` w modelach 62xx leżą wszystkie w X = 0 – podział po szerokości modeli (użytkownik potwierdził).
- Współczynnik B (Głowacki 15.2): rozpiętość na prostej wg odsuwów obu końców, raport łańcucha i kolor w widoku (`span_kind_of`).
- Przęsła pochyłe 1,70 ↔ 1,30: solver liczył dobrze, test w `t`. Stare oczekiwania testów `t` i `tsc` poprawione.
- Strona Słupy w zwijanych sekcjach (Gotowe/Usuń na górze; Słup i karta, Odsuw i strona, Łańcuch; zwinięte: Drugi wysięgnik,
  Regulacje, Izolatory i tekstury). Lico 4,00 m przy rozjeździe samo (`switch_face`).
- Sprawdzone przez użytkownika w exe (06.11): kotwienie środkowe na ceowniku, strut_shift, obrót ręczny, lista izolatorów, podgląd pantografu.

**Decyzje użytkownika (nie wracać):** walidacji „słup ≥ 50 m za kozłem” nie robimy (zapis nagminnie ignorowany); lico automatycznie
tylko 4,00 przy rozjazdach (szlak/stacja – nie); stojące słupy z niezgodnym wykonaniem – tylko uwaga, bez automatu; koncepcja
kotwienia zostaje (koledzy chcieli zaczynać od kotwy – nie).

**Otwarte, kod:**
- ZROBIONE 07.11 po południu: generator `etap0/gen_cantilevers.py` był ROZJECHANY z `traction_cantilevers.txt` (ok. 117 linii ręcznych dopisków: 4490-01,
  `rules pulloff_drop`, `assembly brace`, odciągi 0311–0324) – przenieść do generatora, zanim ktoś go puści.
- Skrzyżowania przewodów nad rozjazdami z ogranicznikiem – ZROBIONE 07.11 po południu (33-0561, zaciski zastępcze; wyżej).
- ~~Walidacje peronowe~~ – nie robimy (użytkownik 07.11).
- ZROBIONE 07.11 po południu: zapis przełączników Widok > Sieć trakcyjna w EditorSettings.
- Obrót od brakujących ciężarów: użytkownik „chyba nie działa” – działa tylko w łańcuchu z kotwieniem środkowym (w teście 0,17° przy
  3 ciężarach); nie potwierdził, na czym sprawdzał.
- Duże: panel „Konstrukcje wsporcze”, dobowa temperatura, zerwanie kotwienia, linie WN/SN/nN (następny temat po sieci), przed PR
  do mastera – czyszczenie imion i ścieżek.
- Czeka na modele/dane od użytkownika: kotwienie 0454, konsoleta 4580, mocowania 0455, LPN-y w kodzie, wysięgnik „z pizzy”.

**Poza repo (07.11):** plugin Substance Paintera `maszyna_brud.py` (brud #3F3832 z Dirt, rdza Rust Coarse #5D3F32 z Metal Edge Wear
tylko na metalu przez Compare Mask, User0 = maska odbić na 0, 4 warianty + eksport new/used/old/extreme) – wysłany użytkownikowi,
w repo go nie ma. Użytkownik nadpisał roczny projekt .spp sieci (maski się przemieszały, autozapisu brak) – do sprawdzenia
„Poprzednie wersje” Windows / stara siatka fbx; AO do przepieczenia (Only Same Mesh Name, krótszy zasięg). Mógł chcieć kopię .spp
przed pierwszym zapisem w sesji (plik 3 GB – tylko jedna/dwie kopie) – nie zdecydował.

## START TUTAJ – 2026-11-06

**Sprawdzone przez użytkownika w exe 06.11:** kotwienie środkowe na ceowniku nogi bramki – działa; `strut_shift` i `turn_by_hand`
– działają; lista izolatorów działa (ale do zawężenia, niżej); podgląd ślizgu pantografu – jest (szukał go). Iet-107 i pozostałe
podglądy też trudno znaleźć – stąd przełączniki w menu Widok.

**Zrobione 06.11 (w exe NIESPRAWDZONE):** suwaki kotwienia dalej zbijały klatki mimo `37e003a` – przyczyna w rendererze:
przęsło przebudowywane przez usunięcie i nowe dokładało fragment do banku geometrii sekcji, a GL 4.6 kasuje wtedy bufor całej
sekcji (cała sekcja na kartę co klatkę). Teraz przęsło wczytywane od nowa w miejscu (`catenary_span_reload`), banki brył z puli.

**Uwagi użytkownika 06.11 – do zrobienia:**
1. ZROBIONE 06.11 (lista „Izolatory tego wysięgnika”, w exe NIESPRAWDZONE). Izolatory: zawęzić wybór do pasujących. Teowniki: 7010→7110, 7020→7120 (rurowe nigdzie nie biorą 7110/7120). Rurowe:
   7100 / 7010 / 7020 w wykonaniu -01 → -02 (plastik, modele wkrótce) albo -25 (25 kV). Dziś lista pozwala wszystko wszędzie,
   także tam, gdzie mocowania nie pasują – ludzie będą to zmieniać bez sensu.
2. Obrót od brakujących ciężarów „chyba nie działa” – w testach liczy się (3 ciężary → 0,17°, z mrozem 0,8°), ale tylko w
   łańcuchu z kotwieniem środkowym i rośnie z odległością od środkowego. Ustalić z użytkownikiem, na czym sprawdzał.
3. ZROBIONE 06.11 (`catenary_view_menu`, w exe NIESPRAWDZONE; zapis w ustawieniach – jeszcze nie). Przełączniki do WSZYSTKICH wizualizacji, obiektów pomocniczych i podświetleń sieci (kolory przęseł od długości, same długości,
   przęsła, Iet-107, pantograf…) – w górnym menu Widok, podmenu „Sieć trakcyjna”.
4. Kotwienie: koncepcja zostaje (koledzy chcieli zaczynać od kotwy – użytkownik: bez sensu, za dużo sytuacji); dołożyć skróty
   klawiszowe. Dziś w trybie sieci znane: WSAD, Q/E, C, X – sprawdzić, co jeszcze zajęte.
5. ZROBIONE 06.11 (wysokość z toru, `track_offset` z Rail; w exe NIESPRAWDZONE). Kotwienie na osobnym słupie: słup ląduje bardzo wysoko – do ustalenia, którą drogą (przycisk) i na jakim typie słupa.
   Kod tworzenia (catenary_anchor_create) bierze wysokość z ostatniego słupa (`pole[1]`), przeciąganie – z główki szyny; nic
   oczywistego. Użytkownik: „Zakotwicz koniec/początek łańcucha”, słup 161x, zero słupa na wysokości drutu jezdnego – przyczyna:
   ostatni słup łańcucha był zwisem bramki (zero na spodzie dźwigara).
10. Skróty: w trybie sieci zajęte bez modyfikatorów: Esc, C (dalej łańcuch; bez zaznaczenia – zakładka Plan), X, Insert, M,
   cyfry (rozpiętość), Del, F (fokus), K (podział toru), End, O, Q/W/E/R (gizmo), F1–F7; litery zakładek toru L G T N U H B P V J;
   WSAD/QE latają kamerą tylko z PPM. Wolne: A, D, I, S, Y, Z (bez Ctrl). Użytkownik: same A i D – nie (pomyłki), Shift+A – tak;
   ZROBIONE 06.11: Shift+A = kotwienie końca łańcucha do stojącego słupa.
6. ZROBIONE 06.11 (`track_offset`, w exe NIESPRAWDZONE). Słup kotwowy: regulacja ±30 m od osi toru, łącznie z samą osią (dziś suwak 1,5–15 m).
7. ZROBIONE 06.11 (catenary_take_settings, w exe NIESPRAWDZONE). Rodzina słupa: ręcznie wybrana ma zostać, a nie wracać przy każdej zmianie do „z toru i odsuwu”. „Karty dla”: domyślnie
   „wg toru”; ręczny wybór tylko dla tego jednego słupa, następny znowu „wg toru”.
8. ZROBIONE 06.11 (dane 311x offset 0.101, 312x width 0.240; G: wgrane). Mocowania do bramek odstają od słupa bramki o kilka cm – sprawdzone 06.11 na modelach z G: (skrypt bbox t3d): noga 3031 to
   dwa C240 (środniki na ±0,30 wzdłuż dźwigara, półki do ±0,217, krawędzie półek ±0,12 wzdłuż toru), 3032 ±0,07. Mocowania
   4610/4620/4630-04: płaszczyzna przylegania na y = 0, zaczepy za półką do +0,041, szerokość 0,55. Solver stawia mocowanie na
   offset 0,121 / 0,071 od osi nogi = krawędź półek + 1 mm. Z danych i modeli luz 1 mm – kilka cm musi być z ustawienia nogi
   w scenerii. Użytkownik: słupy bramek palowych 31xx, z obu stron za bardzo w stronę toru – przekrój trójkątami: 311x ściana
   0,100 (offset był 0,121 jak 3031), 312x ściana 0,120 (dane miały width 0,200).
9. ZROBIONE 06.11 (w exe NIESPRAWDZONE): linie GL_LINES przy Y z jednej strony razem z bryłami – odświeżanie dwa przęsła dalej,
   z bliska bez linii (`scenewalk.cpp` Render_Alpha TTraction).

## START TUTAJ – 2026-11-04

**Sposób pracy od 04.11 (Jan: „sieciowe ficzery dawaj bez osobnych branchy”):** wszystko z sieci commitem prosto na `siec-gl46`
→ push → merge do `wszystko-gl46` → push. `funkcja/*` już nie zakładać. W płytkim klonie `git fetch origin wszystko-gl46` NIE
odświeża origin/wszystko-gl46 – fetch z refspec `+refs/heads/wszystko-gl46:refs/remotes/origin/wszystko-gl46`.
Testy: `tests/catenary/te tests/catenary/data` (argument = katalog danych, bez niego wywala się), wynik 81 OK.

**Zrobione 04.11 (w exe NIESPRAWDZONE):**
- `ff6b4e8` kotwienie środkowe: lina na nodze bramki na ceowniku (assemble_middle jak assemble_anchor dla bramek).
- `37e003a` FPS przy suwakach wysokości kotwienia: bez zmiany naciągu przebudowa tylko przęsła do kotwienia.
- `0486e9d` `strut_shift` (dolne mocowanie ±0,5) i `turn_by_hand` (obrót ręczny ±30°, dodawany do obrotu od temperatury).
- `bbe6e51` bieżnia wspólna nad rozjazdami: `crossing_ends` (0,98 m w planie, 1 m w pionie), także przęsła do kotwień; wpis
  łańcucha `shared <podwieszenie|start> on|off` (on bez sąsiada = parallel na siebie).
- lista „Izolatory” zamiast checkboxa 25 kV (`catenary_scene_insulator_sets`, zestawy z końcówek NNNN-<zestaw>).

**Odpowiedzi Jana 04.11 23:16 (wprowadzone):** każdy izolator wszędzie → override ról `*_insulator` w panelu (`1782366`);
obrót od naciągu = od brakujących ciężarów (`c48d219`); rozjazdowe – nic nie przegapione, brakuje tylko „113x z łapkami 6206”
(128x z odsuwem do słupa) – złożyć ręcznie (wysięgnik „z pizzy”); podgląd pantografu: wysokość przewodu z sieci, w osi toru, pole
pracy + cały ślizg innym kolorem (`65f59a1`, pole pracy 1,45 m ZAŁOŻENIE). Edytor torów: 0 FPS przy patrzeniu wzdłuż dużej
scenerii – wskazywanie toru bez odrzucania w perspektywie, poprawione.
**Na później (pomysł Jana 04.11):** wysięgnik „z pizzy” – baza przechylny/nieprzechylny + ręcznie dokładane części (wieszaki,
łapki, rura odciągu), tylko jedna lina i jeden układ przewodów; przyda się też na sieć zlikwidowaną i w budowie (same ukośniki
z odciągami). Potrzebna od Jana lista baz i części dopuszczalnych do każdej.

## START TUTAJ – 2026-11-01 02:00 (najnowsze, przed starszym START niżej)

**Sposób pracy (Jan):** commit na `siec-gl46` → push → `wszystko-gl46`: pull, merge --no-edit, push → z powrotem `siec-gl46`
(lokalny ref origin/wszystko-gl46 bywa nieaktualny – sprawdzać wynik push). Od 2026-11-01 nowe funkcje na `funkcja/<nazwa>`,
jedna rzecz na commit, opis: tytuł „Obszar: co”, sekcje Co widać / Zmiany zachowania / Uwagi / Zmienia / Wymaga + wpis w
`docs/EDYTOR_ZMIANY.md`. Tłumaczenia w `lang/editor_pl.po` przy pokrewnych msgid (nie na końcu); po każdej zmianie .po kopia CRLF
na `G:\Maszyna2510\lang\editor_pl.po` (nowy folder w outputs, potem commit przez most). Dane do `G:\Maszyna2510\data\` (CRLF).
Nic nie usuwać na dysku Jana; przy przeróbkach – kopia (np. zip). Na proste pytania odpowiadać bez grzebania w kodzie.
Nie zgadywać – pytać. Kontekst kończy się szybko: duże pliki modeli przerabiać skryptem, nie czytać.

**Zrobione 2026-11-01:** `49a3d78` stan przewodów „czarne” (flaga 4), `45fb061` wymienne tekstury (wysięgnik jedną teksturą
siec_trakcyjna/siec*, słup `pole_skin` / `skin` z katalogu, fundament none), `02a80e5` poprawka: wysięgniki na bramkach z siec,
zwisy z tekstury bramki (`drop_gantry`), lista „Tekstura zwisu”. Modele na G: components/, słupy 161x i 1701 → `Map: -1`
(kopia: `G:\Maszyna2510\models\siec_trakcyjna_kopia_20261101.zip`). Dźwigary, zwisy, słupy bramek już miały -1; polbramki/
i bramki/ (stare gotowce) nie ruszane. 4550-05 jeszcze z Map na sztywno (Jan przeklika). `components/6101-02t3d.t3d` – stara
kopia z literówką, nieużywana. Testy po `02a80e5` puszczone 01.11: tc te tk tt ts OK; `t` (wieszaki przęsła 95 m) i `tsc` (schemat 9999) błędy stare, sprzed zmian; `ta` wymaga glm.

**Do zrobienia (Jan 2026-11-01 01:54), w tej kolejności:**
1. ZROBIONE 01.11 (czoło = ½ `length` masztu wzdłuż toru, półka z `width` masztu; test `te`). Kotwienie na nodze bramki nie trafia w ceownik: uchwyty (4520-4/-5, dół 4560) są na osi nogi (środek kratownicy), mają być na
   ceowniku bliższym urządzeniu – przesunięcie w poprzek nogi o pół rozstawu ceowników w stronę kotwienia. Obrót i wysokość dobre.
   `world/catenary_scene.cpp` `assemble_anchor`, gałąź gantry (`c9b6761`).
2. ZROBIONE 01.11 na `funkcja/plik-sieci` (EditorSettings `catenary_file@`, pliki sieci w panelu warstw z klikiem, `catenary_scene_move` + panel słupa „Przenieś do innego pliku”; test `te`; w exe NIESPRAWDZONE). Plik sieci w edytorze się nie zapamiętuje i nie widać go w warstwach – zapamiętać (EditorSettings per sceneria), pokazać w
   warstwach; przydałoby się przenoszenie wpisów/ciągu do innego pliku (Jan rozwiesił przęsło do złego pliku).
3. ZROBIONE 01.11 (`drag_onwards`: przez koniec odcinka na tor dołączony; w exe NIESPRAWDZONE). Przesuwanie słupa poza jeden odcinek toru (przeskok na sąsiedni tor) – niska waga.
   Jan 01.11 01:58: słup wsunięty w drugi słup „skleja się” z nim i wariuje – ZROBIONE 01.11 (`drag_pole` ustalane przy chwyceniu, `pole_in_the_way` 0,5 m; w exe NIESPRAWDZONE).
   01.11 02:35 (Jan): zastrzał 6506 z 102x jako opcja innych rurowych – ZROBIONE na `funkcja/zastrzal-6506`: nadpisania link /
   link_clamp / link_cord_clamp we wpisie, złożenie `brace` (iteracja punktu na wysięgu pomocniczym) dokładane w solve_cantilever_once
   z kontrolą (otwory w uszach, 4760 na rurze), checkbox w panelu słupa; 448/574 wariantów, lista kart bez zastrzału w EDYTOR_ZMIANY;
   test `tc`, `te`. W exe NIESPRAWDZONE. Dla 77x/78x/swing_steady trzeba by dłuższego płaskownika – zapytać Jana (model 6505?).
   01.11 14:30: ODCIĄGI SIECI zrobione na `funkcja/odciagi-sieci` (karty z „z- KATALOG 1 -z.pdf” s. 64–84: 0311–0326, mocowania
   0361/0362/0371/0372 = 4630; Głowacki s. 344–346 PDF 336–338: rys. 13.3/13.5, tablica obniżenia 13.7). Odciąg = podwieszenie z kartą
   31x/32x (schemat `pulloff`), lina nośna w jego miejscu z całej rozpiętości (`pulloff_ropes`, `pulloff_run`), przęsła `pull`.
   01.11 14:50: wielotorowe (pull_from, `pull_start`, przycisk „Odciąg dalej na sąsiedni tor”) i bramki (4630-04 / -05) – zrobione.
   Szczegóły i ZAŁOŻENIA w docs/EDYTOR_ZMIANY.md. Skrzyżowania przewodów nad rozjazdami (ogranicznik) – Jan: odłożone na po środzie.
   01.11 22:00: BUG u kolegi („słupy stoją, drutów brak” po zapisie i wczytaniu) – sieć wprost w pliku warstwy: parse_suspensions
   wpis po wpisie odrzucał łańcuchy (podwieszenia „nie w pliku”). Poprawione na `funkcja/wczytywanie-sieci`, test te (zapis + wczytanie
   drogą scenerii). Przy okazji: earthing z Pending, podwójne składanie odciągów przy wczytaniu.
   01.11 22:15 (Jan): ±0,5 bez przełączania krótki/długi (toward z rodziny karty) i „Przepnij na inny tor” (`catenary_retrack`) –
   `funkcja/odsuw-i-tor`, w exe NIESPRAWDZONE.
   01.11 22:30 (Jan): półbramki 1901 – ESN-544 turn 90, mocowania wyk. 04 na nodze (karta 0361 wyk. 4), domyślny zwis 4840
   (kolejność rodzin z wpisu dźwigara) – `funkcja/polbramki-1901`.
   01.11 22:40 (Jan): drobnica (np. 4050) znikała po kilkudziesięciu metrach – próg wielkości na ekranie (0,003) rendererów
   GL4.6/Vulkan (CPU scenewalk.cpp i GPU instance_cull.comp); części sieci (m_catenary) z niego zwolnione, zostają ich własne
   zasięgi LOD z Model3d.cpp – `funkcja/drobnica-lod`, w exe NIESPRAWDZONE.
4. Po środzie: kotwienie 0454 (4550-1/-2/-5/-6/-7, tyły 4550-8 do 03 i 4550-9 do 04, 5050-1 – model od Jana), konsoleta 4580
   (dwa modele), Iet-107 (uchwyty odległościowe 4.6.1.8, YwsC 345 daN / Y 14 m – decyzja Jana). Malowanie wariantów tekstur
   (Jan); tekstury 161x_{new,used,old}_{gray,white}, 1701 do przemalowania (na razie siec_trakcyjna_ph/beton1).

## START TUTAJ – 2026-10-30 01:00 (najpierw to)

**31.10 15:50 (Jan):** nowe słupy przy ciągnięciu łańcucha (i przęsło z szablonu) idą do pliku tego łańcucha, dopóki jego ciągnięty
koniec nie ma kotwienia (`catenary_continue_file`); bez łańcucha – plik z panelu. Łańcuch nie łączy słupów z różnych plików.

**31.10 14:40 (Jan):** na żadnej karcie przęseł naprężenia nie ma wysięgników samej liny ani drugich uchwytów przewodów. Słup krzyżowy:
JEDEN wysięgnik „z” (120x, grupa n_tube_zero, przewody wprost na rurze) sieci pracującej, sieć poderwana przechodzi obok swobodnie (nie
ma jej na liście łańcucha); wyjątek 13-0062-35, słup środkowy: dwa podwieszenia jedno nad drugim (dwa 120x, drugi `shared_pole`, lina
+0,30 – ZAŁOŻENIE). 117x/118x, 102x i wysięgnik samej liny wyrzucone z szablonów; 0060-20: K2 work/lift, K3 lift/work. Dwa przewody
jezdne na podwieszeniach dopiero w kartach 13-0071, 0073, 0075 (nie w szablonach).

**31.10 14:30:** wstawianie szablonu przęsła LPM przy torze na każdej stronie (`catenary_intent` celuje w tory przy `overlap_placing`);
kotwienie z szablonu staje na istniejącym słupie do 6 m od miejsca z karty (`on`); w panelu kotwienia z własnym słupem przycisk
„Przepnij na istniejący słup” (`anchor_move`, LPM na słup, Esc anuluje, Ctrl+Z cofa).

**31.10 14:20 (Jan: przęsło zwarte wykryte, łączników nie ma):** `overlap_connector` rysował łącznik 33-0640 tylko, gdy wspólne było też
przęsło PRZED – w czterosłupowym jest jedno wspólne. Teraz: przy każdym słupie krzyżowym, czyli na końcu części wspólnej (przęsło przed /
za nie jest wspólne), 1,5 m od słupa, w obu końcach. Zwarte = ten sam zasilacz (nie none) i bez `isolated` (tak samo w panelu). Test `te`
(`catenary_chain_connectors`). Plik Częstochowy przeliczony na współrzędne względem `origin -16000 0 0` (kopia `cze_nowa_siec_przed_originem.scm`).

**31.10 wieczór: SZABLONY PRZĘSEŁ NAPRĘŻENIA (w exe NIESPRAWDZONE, nowy plik `world/catenary_overlap.cpp` w CMakeLists – odświeżyć projekt).**
Karty z Katalogu ESN tom 1 (s. 36–52 PDF „z- KATALOG 1 -z.pdf”: 0060-3/-4/-10/-20/-26/-30/-32/-35, 0062-30/-32/-35, 0068, 0078-3/-4/-10/-30/-35)
i Kolprojekt_2010-1.PDF s. 19–20 (0060-36/37) w `data/traction_overlaps.txt` (19 kart; G: zapisany 31.10, 7694 B): słupy z odległościami
i rolami sieci A (dochodzi, kończy się kotwieniem) i B (zaczyna się kotwieniem, idzie dalej): anchor / work / lift / -, `same` = rozstawione
na konsoli. Odczyt kart: 0060 na prostej, 0062 na prostej (K+P na jednym słupie albo 4/5 słupów), 0068 kombinowane, 0078 na łuku (P i K
osobno, odsuwy z tablic 0027 – tu z 0,20, ZAŁOŻENIE); K–P 3,0 m ZAŁOŻENIE; 0060-37 = 0060-36 ZAŁOŻENIE. Edytor (strona Druty, „Przęsło
naprężenia z szablonu”): lista kart typu sieci łańcucha (albo wszystkie), „izolowane”, „zamień sieci”, „w drugą stronę”, przycisk i LPM
w miejscu pierwszego słupa krzyżowego. Słup z dwiema sieciami: work+lift → 117x/118x (grupa n_tube_second) + wysięgnik samej liny dla sieci
poderwanej (`catenary_rope_lift_create`), work+work → 102x; sam lift → zwykły wysięgnik podniesiony o `lift`; kotwienia na słupach
kotwowych karty (`data.height` = kotwienie przewodów, gdy ≠ 6,70; rozdzielone kotwienia jeszcze nie). Łańcuch A = ciągnięty (dopisane
słupy), B = nowy (ten sam typ, przy izolowanym zasilacz „<A>_2”), dalej ciągnie się B. Izolowane: wpis łańcucha `isolated start|end`
(bryły zastępcze izolatorów 2 m od słupa krzyżowego w przęśle do kotwienia), w panelu przęseł naprężenia checkbox „przęsło izolowane”
(`catenary_overlap_isolate`: flagi obu łańcuchów + zasilacz łańcucha wychodzącego). Test `te`.

**31.10 po południu (drobnica, w exe NIESPRAWDZONE):** `origin` dla dyrektywy `catenary` i wpisów sieci (`shift_suspensions`, zapis
z edytora względny; convert.py już bez dodawania originu – plik Częstochowy z pierwszej konwersji do powtórzenia albo dyrektywa poza
blokiem origin); głowica 4170 obracana w kierunek liny (`rope_direction`); ramiona 6207/6208 → dopisek przęsła `spread start|end 0.10`
(Traction.cpp, catenary_span_assign, build_geometry: 0,10 w uchwycie → rozstaw typu do pierwszego wieszaka); przycisk „Lina B przez
wysięgnik samej liny” (panel drugiej sieci); lina nośna na zewnątrz łuku w edytorze (`curve_messenger` w traction_layout.txt, wartości
na oko); naciąg przy brakujących ciężarach tylko po stronie kotwienia względem kotwienia środkowego. Typ wieszaka (0570–0579) – nie
ruszany, bez kart nie wiadomo, jak wygląda podwójny.

**31.10: obrót wysięgników od temperatury (Jan: „punkt zerowy na kotwie środkowej”, bez niej nie liczymy; „ma być fajnie, nie przekombinować”).**
W łańcuchu z `middle` lina przy podwieszeniu przesuwa się o α·L·(t − 10 °C) od kotwienia środkowego (L wzdłuż łańcucha, α Cu 17e-6,
Al 23e-6; `swing_shift` w catenary_scene.cpp). Wysięgnik (wszystkie części poza słupem, fundamentem, `*_mount`, `*_back`, `*_console`,
`*_rod`) obraca się wokół pionu przez `strut_hinge` tak, żeby uchwyt liny przesunął się o ten przesuw wzdłuż toru; bez zawiasu (wpis
bez słupa) – bez obrotu. Końce przęseł idą za nim (`swing_wire` / `swing_rope` w `raw_point`). > 12° – uwaga w logu. Przebudowa:
`catenary_scene_temperature` (suwak pogody, `settemperature`), zmiana / usunięcie łańcucha, po wczytaniu. `catenary_scene_swing(i)` – kąt.
Test `te` (−20 °C: ±0,64° na 60 m). Obracają się wszystkie wysięgniki na zawiasie, także „nieprzechylne” 12xx i teowniki (Jan: „po to jest
zawias”), na łukach też (Głowacki s. 357: korygować ukośniki wg temperatury i odległości od kotwienia). ZAŁOŻENIA: oś pionowa, nie przez ucho odciągu; wysięgnik idzie za liną nośną (przewody stalowe/Cu – różnicę biorą wieszaki).
W exe NIESPRAWDZONE.

**GAŁĘZIE (od 29.10): pracujemy na gl46.** `siec-gl46` (= `feat/gl46-migration` kolegi + sieć), `bujanie-gl46`, wspólna
`wszystko-gl46` (Jan ją buduje, VS 2026: `cmake .. -G "Visual Studio 18 2026" -A x64` w `build-gl46`, submoduły Vulkana).
Każda zmiana sieci: commit na `siec-gl46` → push → merge do `wszystko-gl46` → push. Stare `siec-trakcyjna` / `wszystko` (GL 3.3)
stoją na 2fab5e1 / 84a97dc – przenosić tam tylko na prośbę Jana („przerób pod gl33”). Nowe rzeczy kolegi: merge jego gałęzi.
Bujanie na gl46: stuki i przysiad na przerwach szyn z jego `track_rails` (`TTrack::rail_gaps()`: krzyżownica `frog()`, iglice
`blade()`, skrzyżowania `rail_crossings()`); tor cięty na przecięciach bez zwykłych styków.

**Zrobione w nocy 29/30.10 (Jan: „ogarniaj po kolei, zaczątek wszystkiego”, bez modeli). W exe NIESPRAWDZONE – tylko testy i składnia.**
1. Uwagi 26.10: „Zwis na drugą stronę toru” (`catenary_drop_flip`, karta dobierana od nowa); zwis przy skosie dźwigara do toru
   > 2° stoi równo z dźwigarem, wysięgnik obraca się (`drop_turn` w scenie, `cantilever_umbrella::turn` – słup z mocowaniami obrócony
   wokół osi); suwak „Górne mocowanie przesunięte” ±0,5 m (`stay_shift` we wpisie, dobór odciągu z rodziny części, 07xx/10xx/11xx/12xx);
   „Tryb ekspert” (chowa ±0,5, własne hk, górne mocowanie, rozstawione, linę z innego wysięgnika, pojedyncze elementy dźwigara, obrót bramki).
2. Edytor: zwis przeciągany po dźwigarze (druty zostają, karta od nowa – `catenary_drop_spot`); wysokość wspólnego słupa bramki idzie
   do sąsiedniego przęsła; przyciski lica szlak 2,50 / stacja 2,20 / rozjazd 4,00 + podpowiedź przy rozjeździe (`catenary_by_switch`).
3. Półbramki 1901 i bramki T: `mast … semi <Beam_out> [sides 2] drop 4840` w traction_supports.txt (4 wpisy z .inc), katalog robi z nich
   dźwigar-„single” bez modelu; stawianie jak bramka (drugi klik = kierunek). Zwisy 4840-2…-5 (depth 0,20). ZAŁOŻENIA (pytania wysłane
   Janowi 29.10 ok. 23:45): dźwigar w modelu wzdłuż +X, zero w osi słupa; Beam_out od osi; 4840 wyk. 05, 0,20 m w stronę toru.
4. Przęsła naprężenia: wspólne przęsła łańcuchów (końce przewodów < 0,8 m) wykrywane same – `parallel` po wczytaniu
   (`link_overlaps`, raz) i w edytorze (`span_parallel`), odpinanie bieżni przy usuwaniu przęsła; `catenary_chain_overlaps` (słupy
   krzyżowe, zwarte = ten sam zasilacz); panel łańcucha: lista przęseł naprężenia + przycisk „Podnieś przewód odchodzący o 0,30 m”;
   łącznik 33-0640 proceduralnie (`overlap_connector`, 1,5 m za słupem krzyżowym, łuk między linami + S do przewodu – ZAŁOŻENIA).
5. Izolatory sekcyjne: `insulator <po podwieszeniu> resin|ceramic <zasilacz|->` w łańcuchu, przęsła za nim z jego zasilacza
   (przęsło z izolatorem jeszcze ze starego – ZAŁOŻENIE), bryły zastępcze w połowie przęsła; edytor przy słupie łańcucha; wybór
   zasilacza z listy `Powergrid`. Iskry, modele, podział przęsła – później.
6. Uszynienie grupowe: wpis `earthing poles … endearthing`, uchwyt z klucza słupa `earthing`/`earthing_back` (6120-01/-02/-07+08),
   0,075 m nad mount_max (ZAŁOŻENIE), lina rysowana przez przęsła łańcuchów między kolejnymi słupami (strzałka 1 %); zakładka
   „Uszynienie” w pasku (klikanie słupów, „Wzdłuż łańcucha”). 6840 na bramkach, końce lin – później.
   Poprawka 30.10: jeden uchwyt na słup – wpisy z tym samym typem słupa w tym samym miejscu (parasol, para rozstawionych, trzeci
   w osi) to jeden słup; obrót z wpisu, który słup stawia (przy rozstawionych płaszczyzna przez punkt na konsoli). Edytor nie dodaje
   drugiego wpisu tego samego słupa (klik i „Wzdłuż łańcucha”); lina łączy kolejne słupy, nie kolejne nazwy.
7. 30.10 wieczór (edytor, renderer):
   - zakładki: Słupy (Wstawianie / Tylko edycja, Ins), Bramki (duży przycisk, Wstawianie / Wybrana bramka), Półbramki (nowa:
     LPM słup + kierunek, bez mocowania), Druty (bez kotwień), Uszynienie, Kotwienia (nowa: końcowe 1 i 2, środkowe);
   - mocowanie dźwigara domyślnie górne, wybór ukryty przy słupach z jedną wysokością (1901); półbramki 1901 `turn 180`;
   - zygzak Iet-107 tylko wyrównuje odsuwy, strony (krótki/długi) zostają, pomija rozjazdy i przęsła naprężenia;
   - strefa wiatrowa w trybie eksperta (wpływa tylko na rozpiętość nominalną);
   - przęsła naprężenia wykrywane po przebiegu przewodów (0,8 m w poprzek, 1 m w pionie, ≥ 70 % obok siebie), panel pokazuje
     najbliższe przęsło, gdy nic nie wykryto;
   - druty i liny kotwień na 4.6: kolor × (otoczenie + ½ słońca), bez starych mnożników (były czarne / świeciły szaro);
   - miniaturki: `eu07 -generate-nodebank-previews -catenary` (modele z traction_supports.txt, bramki z teksturą bramki_new1),
     edytor pokazuje je przy słupach bramek / półbramkach i w podpowiedziach list.
7. Przechył słupa w poprzek toru: `lean <°>` (do ±5), słup z mocowaniami obrócony wokół podstawy; suwak ±1,5° przy słupie i
   „Lekki przechył słupów łańcucha” (0,1–0,5°, stały dla nazwy). Parasole / rozstawione / bramki bez przechyłu.
- G:\Maszyna2510\data\traction_supports.txt zapisany 30.10 00:50 (45830 B). Tłumaczenia w lang/editor_pl.po.

**Iskrzenie pantografu (30.10 wieczór, Jan: „mamy renderer 4.6, pierdolnij iskrzenie na mrozie”):** `world/catenary_arcing.*`
(symulacja, niezależna od renderera): oblodzenie z pogody (`icing()`: od +1 °C w dół, szczyt ok. -3 °C, mgła < 2 km / opady
zwiększają, silny mróz mniej; każde przęsło ×0,4–1,6 stałe z adresu), łuki losowo przy jeździe pod oblodzonym przewodem (częstość
z prędkości i prądu, na postoju nic), zawsze przy przejściu na przęsło innego zasilacza pod prądem (izolator sekcyjny, izolowane
przęsło naprężenia) i przy oderwaniu ślizgu pod obciążeniem. Iskry: krople lecą z prędkością pojazdu + rozprysk, opór 3,5/s,
grawitacja, 0,2–1,2 s, stygną biało-żółte → czerwone. Wołane: `TDynamicObject::pantograph_arcing` (pętla pantografów, punkt
styku z przewodu w płaszczyźnie pantografu), `catenary_arcing::update` w drivermode obok cząsteczek, `clear` przy nowej scenerii.
Renderer 4.6: `Render_catenary_arcing` po cząsteczkach – smugi linii, mieszanie addytywne, kolory > 1 (bloom), rdzeń łuku z
zygzaków; światło łuku w `gfx::local_lights::gather` (niebiesko-białe, bez cieni, do 60 m; Vulkan dostaje światło, smug nie).
Wszystkie liczby (oblodzenie, częstości, czasy, kolory w hex, światło) w `data/traction_arcing.txt` (opcjonalny, domyślne w kodzie,
`catenary_arcing::parameters()`), strojenie bez kompilacji. Mocne oblodzenie (od `sustain_from`) = ciągły słaby łuk z iskrami +
błyski na nim (Jan 30.10 21:41). Błysk przy pierwszym dotknięciu (`touch_strength`: falowniki, lód, prąd). Dźwięk: opcjonalny wpis `pantographarc: <plik>` w .mmd pojazdu (nie ma pliku – cisza). Ustawienia: `catenary.arcing yes|no`,
`catenary.arcing.scale <0-10>` (Globals). Test: `ta`. W exe NIESPRAWDZONE.

**Odpowiedzi Jana 30.10 09:04 (wprowadzone):** dźwigar 1901 „chyba” wzdłuż +X; Beam_out OD ŚCIANY słupa (offset 0,30 = W/2);
4840 stoi tak samo jak 4850 (0,12 w stronę toru), ESN-544 na odwrót (0,25 w stronę toru, bez obrotu); 4840 i ESN-544 pasują do
1901 i ESN-540 (`drop 4840,ESN-544`, `drop_fits` / `drops_interchangeable`); 6120 „chyba skończone”; 1711 i rodziny 150x/160x
dojdą z modelami (wymiary z katalogu ESN wtedy). Mocowania zwisów nadal wyk. 05 (ZAŁOŻENIE).

**Czeka na Jana (stare):** odpowiedzi na 4 pytania (półbramki, 4840, wymiary 1711, 6120 gotowe?); test w exe wszystkiego powyżej;
dalej stare: 101x jako uchwyt wyżej, spread 4890, 4690-04 na masztach, obejma 0,15 m.

## Poprzedni start – 2026-10-29 23:00

**Zmiany kolegi (renderer GL 4.6) na kodzie z siec-radio** – gałąź `feat/gl46-migration` w MaSzyna-EU07/maszyna: zmergował
siec-radio (619f048) 26.10 16:36 i dopisał 5 commitów sieci. Przeniesione do `siec-trakcyjna` cherry-pickiem (`-x`, hash
oryginału w opisie): 23211800 zygzak wg Iet-107 (prędkość ≤/> 160, odsuwy prosta/łuk, raport łańcucha, krok przęsła
„przy kursorze / zalecane / własne”, zamiana krótki↔długi klawiszem X, przesuwanie kotwień, wysięgnik na słupie kotwowym);
5f93c7c2 zapis sieci wg aktywnej warstwy; d794b1e7 części sieci poza edycją węzłów, przeciąganie słupów kotwowych;
e19c788f sieć jako zwykłe wpisy `node … suspension|chain|gantry|anchor … end<typ>` wprost w plikach scenerii (obok dyrektywy
`catenary`, która dalej działa); 82d38424 wczytywanie takich wpisów z includów.
- Konflikty rozwiązane: panel odsuwu – jego układ (zygzak / zaznaczony słup + przycisk zamiany) z naszym suwakiem ±0,5
  (`catenary_stagger_slider`; ostrzeżenie Iet-107 nie przy ±0,5); `editor_mode::save` – jego gałąź ma funkcje edytora,
  których u nas nie ma (ortofotomapa, składy, noses, switch_store) – zostało nasze + jego `layerstatements` / `catenaryblocks`.
  `editor_mode::fly_to` przeniesiony z jego gałęzi (raport łańcucha leci kamerą do słupa).
- Testy: atrapa `tests/catenary/mock/scene/scenelayers.h` (catenary_scene.cpp pyta o `scene::Layers.handle()`); wszystkie OK.
- UWAGA przy następnym wypychaniu na `siec-radio`: jego gałąź ma już te 5 commitów i `fly_to` – „sam kod” liczyć względem
  tego, co jest u niego (pliki sieci z `feat/gl46-migration`), nie względem 619f048, bo inaczej dostanie zdublowane zmiany.
- Renderer: na jego gałęzi GL 3.3 przeniesiony do `rendering/opengl46` (klasy przemianowane); w master i u nas bez zmian.

**Uwagi Jana zebrane 26.10 (do zrobienia po środzie, jeszcze nie zaczęte)**
- przycisk przekładania zwisu bramki bez parasola na drugą stronę toru (ta sama odległość od osi; karta może przejść z
  krótkiego na długi wysięg),
- wysięgniki na zwisach przy skosie bramki do toru do ok. 2°: zwis skośnie względem dźwigara; powyżej 2° zwis równo z
  dźwigarem i obrót wysięgnika (razem z wysięgnikami obrotowymi),
- dla rurowych włączany suwak ±0,5 m wysokości górnego mocowania (dobór krótszej / dłuższej rury lub pręta),
- tryb ekspert w edytorze chowający zaawansowane opcje – podział wstępny, do poprawki po opiniach ludzi.

## Poprzedni start – stan na 2026-10-26 10:00

**Jak pracujemy (stałe zasady)**
- Repo Jano211/maszyna_, gałąź robocza `siec-trakcyjna`. Każdą zmianę: commit → push → merge do `wszystko` → push (Jan buduje
  exe z `wszystko`). Na `siec-radio` NIC bez wyraźnej prośby Jana (25.10: „nie wypychaj takich pierdół na siec-radio”); tam
  tylko „sam kod” (bez tests/, notatek, danych) jako jeden commit na prośbę – ostatni 619f048 (26.10 01:10), robiony przez
  `git diff <ostatni zsynchronizowany stan siec-trakcyjna> siec-trakcyjna -- . ':!tests'` nałożony na origin/siec-radio.
- Dane `tests/catenary/data/traction_*.txt` → `G:\Maszyna2510\data\` przez most do komputera Jana: CRLF, plik przygotowany
  w NOWYM folderze `/mnt/user-data/outputs/<nazwa>/`, po zapisie sprawdzić rozmiar na G:. Stan na G: 26.10 01:45:
  traction_cantilevers.txt 658707 B, traction_tensioners.txt 57356 B, traction_supports.txt 43016 B, YC120-2CS150 / YC150-2CS150
  po 930 B.
- Testy: `sh tests/catenary/build.sh` (tylko buduje), potem `./tests/catenary/{ts,tsc,tc,te,tk,tt} tests/catenary/data/`
  (`sim` bez argumentów wisi). Składnia pojedynczych plików exe: `/tmp/claude-0/syn.sh <pliki>` (-fsyntax-only; skrypt trzeba
  odtworzyć w nowym kontenerze: g++ -std=c++20 -fsyntax-only -w -Dnear= -Dfar= -Dsmall=char -Dinterface=struct
  "-Dhyper=long long" -include stdafx.h z include'ami ref/*). Makra Windows `small/near/far/interface/hyper` – nie używać jako nazw.
- Jan: pytać zamiast zakładać; bez wizualizacji / obrazków, chyba że poprosi; pisze krótko i dosadnie, testuje w exe i
  przysyła zrzuty. Gdy mówi „pierdolnij coś na oko / byle działało” – wolno dać ZAŁOŻENIE, ale zapisać je tu.

**Zakres czasowy:** do środy 28.10 (limit) przerwa. Ciąg dalszy w środę po północy.

**Zrobione 25/26.10 (ten odcinek, szczegóły niżej w datowanych wpisach)**
- Kotwienia: 5040 na mount_top/mount_bottom i do poziomu rolki (`pivot … rise`), dolna 5090 odwrócona, 4600 w rolkach
  szeregowych rozstaw 7 cm, 4440-5 odwrócony, długości 4470-04 5,51 / 5070-02 4,485. Sieci bez danych w urządzeniach:
  `network <symbol> as <kod>` w traction_tensioners.txt (YC95-2C→4, YC120-2C→3, SKB70-C→10, YpC120-2C/YpC95-2C→26), bez wpisu –
  pierwsze dane urządzenia + log.
- Kotwienie środkowe: V i zaciski na linie nośnej liczonej DOKŁADNIE jak rysowane przęsło (kierunek przęsła, linki Y tylko gdy
  przęsło je dostaje – `span_y_at`, naciąg z `span_tension`); na teownikach lina przez osobną obejmę 4160-01 obok siodła,
  0,15 m w stronę słupa (ZAŁOŻENIE na oko); kotwienia środkowe na teownikach składane od nowa po złożeniu wysięgników.
- Solver przęsła się nie poddaje (`solve_span_points`): przy błędzie bez Y, potem bez wieszaków; lina pod przewodem
  podciągnięta 2 cm nad niego (końce zostają). Stary wygląd tylko dla przęseł < 1 m.
- Wysięgi pomocnicze rozstawione 0167 na belkach 4690 + wysięgnik samej liny między nimi: A i B w liście łańcucha (przewód
  łamie się na obu, każdy z własnym odsuwem), `messenger_from A M`, `messenger_from B M`; gdy jeden wysięgnik trzyma linę w dwóch
  sąsiednich punktach – lina w ich punktach = lina M przesunięta wzdłuż łańcucha (`held_rope`); linki 0167: obejma 4210 jedzie po
  rurze pod linę (`across steady cord_clamp messenger 0` w assembly aux_steady, też w gen_cantilevers.py). Edytor: przycisk
  „Sama lina: przewody prosto obok” (A, M, B → A, B + messenger_from). Jan 01:55: „można powiedzieć, że sukces”.
- Uchwyt liny wyżej: `above_pole` w podwieszeniu (mocowania bez mount_max – tymczasowo, słupy za niskie); panel łańcucha:
  suwak 0,20–2,50 m + „Uchwyt liny wyżej” (129x, potem 1002–1015 wg pasma A, `shared_pole`), łańcuch bierze linę przez niego;
  `keep_lifted` – zmiana karty i przeciąganie słupa nie gubią above_pole i podniesionej liny.
- Odsuw: pole „±0,5” przy suwaku – suwak ze znakiem −0,50…+0,50 (rozjazdy; na szlaku niedozwolony).

**Czeka na Jana (test we wtorek 27.10)**
- 101x jako uchwyt liny wyżej: przed poprawką keep_lifted „słup za krótki”; czy po przebudowie się składa, a jeśli nie – jak
  go postawił (przyciskiem czy jako zwykły / trzeci w osi).
- Dalej otwarte: zrzut spread 4890 „rury nie trafiają w mocowania”; gdzie idzie 4890-04; odciągi 0311–0326 (koniec liny, modele);
  obejma = 4160-1?; punkty 4690 w Y = 0?; 4690-04 przypisać masztom bramek 30xx/31xx?; odstęp obejmy 0,15 m na teowniku.

**Po środzie – kolejność (ustalone)**
1. Półbramki: `t_gantry` (bramka w kształcie T, dźwigary na dwie strony) i `semi_gantry`; 1901 mają wymiary w .inc i gotowe
   modele (Jan 25.10 23:28); kod pojedynczych elementów dźwigara (`gantry … mast … tip`) i dźwigary 1910 już są.
2. Izolatory sekcyjne (zawsze w połowie przęsła, 3 modele: żywiczny 1 przewód, żywiczny 2 przewody, ceramiczny; iskry
   cząsteczkami; Movera nie ruszamy) + zasilanie / sekcje w edytorze.
3. Przęsła naprężenia: wykrywanie + łączniki międzysekcyjne 33-0640…0659 (Kolprojekt 2010 s. 55; modele placeholder, linki
   proceduralne).
4. Uszynienie grupowe – nowa zakładka „Uszynienie” (6120 karta 0805 na słupach, na górze słupa z marginesem 0,15; 6840 karta
   0807 na bramkach, zero na górze dźwigara = zero + 0,90, 1–3 szt.; później 6130 karta 0806; LPN później w tej zakładce).
5. Przęsła samego przewodu, podwieszenia mostowe / tunelowe, LPN, przewody wzmacniające.
- Koncepcja „stanowiska” (`station <punkt> wires <A> <B>`, przewód prosto przez wysięgniki) – zaakceptowana przez Jana, ale
  niepotrzebna przy łamaniu na A i B; do użycia, gdyby przewód kiedyś miał iść prosto.

## Wcześniejszy start – stan na 2026-10-25 01:05 (kotwienia; wcześniej edytor sieci, bramki, łańcuchy)

- **Ustalenie z Janem 2026-10-25: do środy (limit tygodniowy) ŻADNYCH NOWYCH TEMATÓW – tylko domykanie rozgrzebanego** (poprawki
  po jego oględzinach w exe, modele mocowań i malowanie słupów robi on). Jan przetestuje sieć „w jakiejś Częstochowie”.
- Zrobione w odcinku 2138 (24/25.10, szczegóły KOTWIENIA.md): brakujące ciężary skracają sieć (tablica przewodów: przekrój,
  moduł), kotwienia: stałe 0403/0413/0423 (odmiany 10, 20, 32), rolki szeregowe 0471/0480 z 4600-2, rozdzielone 0482/0486
  (dwa stosy, 5040-2, ramy 5090), 2+2 na jednym stosie 0461-2x2 (dwie 6403), środkowe 0406/0408 (bryły zastępcze zacisków,
  V z liny nośnej z solvera przęsła, suwaki wysokości), uchwyty 4520 dla 1665–1667 i 1701 (width 0,21), przekładka 6411 na
  sworzniu ucha, `@90` – obrót części łańcucha, rodzaj kotwienia w edytorze, typ sieci kotwienia z łańcucha.
- 2026-10-25 wieczór (Jan 19:10 „zrób wszystko co możesz, bez modeli”): ZROBIONE – sieci Y 36/37 w kotwieniach (stałe jak 20,
  środkowe, rozdzielone wg 0019-2/-3: Ø306 36: 18 / 14 żel. + 14, 37: 15 / 14 + 14; Ø400 36: 18 / 28, 37: 15 / 28; naciąg
  przewodów 36/37 2966 daN dopisany do plików typów – z 28 ciężarów), kotwienia środkowe 0418 (jednostronna izolacja: 0418 =
  7150, 0418-2 = śruba rzymska 4420) i 0416 (do dźwigara bramki: środkowe podwieszenie na zwisie, liny od spodu dźwigara nad
  liną nośną do zacisków ok. 3,00 m, 4590 i 7150 jako bryły zastępcze, bez urządzeń na słupach), kotwienia stałe 0404 (same
  przewody) i 0405 (sama lina), w łańcuchu `anchor_start_contact`/`anchor_end_contact` – przewody na osobnym kotwieniu (na innym
  słupie), główne trzyma samą linę (edytor: „Przewody jezdne zakotwione osobno: na innym słupie”, lista rodzajów wg roli).
  Obejma przy teownikach (Jan 19:49: kolprojekt1.pdf s. 154–162, stare karty 0413–0435): na starej 33-0418 lina kotwienia
  przechodzi przez poz. 1 = 4160-1 na wysięgniku środkowym, bez zacisków 1 m → przy wysięgniku teowym (assembly tee_*) lina
  idzie przez obejmę na wysokości liny nośnej (bryła zastępcza; ZAŁOŻENIE: obejma = 4160-1). 2026-10-26 (Jan: „miała dostać to mocowanie obok”): obejma = drugi model 4160-01 jak siodło liny, przesunięty 0,15 m po teowniku w stronę słupa (ZAŁOŻENIE na oko), lina kotwienia przez nią; kotwienia środkowe na teownikach składane od nowa po złożeniu wysięgników (catenary_scene_resolve). Stara 23-0416 ma zaciski ~2,0 m
  (nowa 3,00 m – zostaje nowa). W tym zakresie są też 23-0419 (kotwienie przewodu wzmacniającego AFL – po środzie) i 33-0431…0435
  (sekcyjne przerwy izolacyjne).
- 2026-10-25 20:03 ustalenia (PO ŚRODZIE): izolatory sekcyjne zawsze NA ŚRODKU przęsła (przęsło dzielone na pół, wstawka `*`);
  modele Jana: żywiczny na jeden jezdny, żywiczny na dwa jezdne, ceramiczny (zawsze ten sam); zasilanie w edytorze (podstacje,
  kabiny, sekcje, przęsło zasilane), punkty izolujące 0441–0443, izolacja w przęśle naprężenia 0447; iskry (izolator pod prądem,
  losowo przy mrozie) – cząsteczki + dźwięk. Przepalenie ślizgu – NIE (Jan: „w movera nie wchodzimy”).
- 2026-10-25 20:10–20:25 KONCEPCJA (PO ŚRODZIE, zaakceptowana): wykrywanie przęseł naprężenia i łączniki międzysekcyjne.
  Wykrywanie: pary łańcuchów z kotwieniami na przeciwnych końcach i wspólnymi słupami (punkty słupów do ~0,5 m albo przewody
  równolegle < ~0,6 m na ≥ 20 m); słupy krzyżowe = wewnętrzne słupy części wspólnej (K1, K2 z kart 0060); ten sam zasilacz/sekcja
  → zwarte (33-0640), różne → izolowane bez łączników; wymuszenie wpisem w łańcuchu (`overlap <łańcuch> insulated|connected`).
  Przęsła części wspólnej dostają `parallel` same. Łącznik 33-0640 (Kolprojekt 2010 s. 55) „przy każdym słupie krzyżowym”:
  linka 9815-9 łukiem między linami nośnymi (zaciski 6605-6/-8), wydłużone „S” w dół do przewodów (6601-1/-2), w sieciach
  dwuprzewodowych mostek 9861-1 1 m; długości linki z tabeli (3,4,26,30: 6,0; 10: 4,0; 20: 9,0; 32,35,36,37: 5,0); sieć 20 pętle
  do obu sieci. Linki proceduralne, zaciski bryłami zastępczymi (Jan). ZAŁOŻENIA do potwierdzenia: łącznik 1,5 m od słupa
  krzyżowego w stronę przęsła zwartego; „S” do przewodów sieci, która przy tym słupie jedzie pod pantografem (nieporwanej).
  0641 (przez odłącznik) i 0642–0659 (sieć stacyjna, przewód rozdzielczy 3 kV, kabel zasilacza, C120-2C) – razem z zasilaniem.
- 2026-10-25 20:25 modele 4690 od Jana (components): 4690-01…05 belki 1,80 m, punkty `mount_1`/`mount_2` X ±0,785 (rozstaw 1,57 m
  jak na karcie 33-0519), Y 0, Z 0; Y modeli: -01 −0,065..0, -02 do +0,119, -03 do +0,267, -04 do +0,041, -05 do +0,170 (obejmy
  za słup); 4690-06 mała część (X −0,17..0,15, Y −0,03..0) – pewnie tył z nakrętkami. Wykonania wg Jana: 1 C120–160 (161x-11..-13),
  2 C180/200 (161x-14/-15), 3 beton (1701), 4 kratowy 600 (maszty bramek), 5 wsporniki bramek (zwisy). Pytania: punkty mocowań
  w Y = 0 (na płaszczyźnie słupa, nie przed belką?), 4690-06 do których wykonań, dwuteowniki 1665–1667, karta samego wysięgu
  pomocniczego (rura 6111 + izolator + ramiona; czym trzyma się drugi koniec – linka do wysięgnika liny?).
- 2026-10-25 21:40 ZROBIONE: rozstawione wysięgi pomocnicze = karta 0167 (`aux_steady`: 6111 na 7110, 6203 + 4260, linka do liny
  nośnej; już w danych i w katalogu edytora – grupa „Teowniki – wysięgniki pomocnicze”) na belce 4690 (`steady_console` w słupie:
  161x C120–160 → 4690-01, C180/200 → -02, 1701 → -03, zwisy 4850 → -05; maszty -04 jeszcze nie; dwuteowniki – nie występuje, Jan).
  Wysięgnik bez ukośnika i odciągu w parze rozstawionej idzie na 4690 (rozstaw 1,57 m), reszta na 4890. Punkty 4690 Y = 0 jak w
  modelu (do potwierdzenia). Test w test_cantilever.cpp.
- 2026-10-26 02:00 Jan: układ z wysięgami 0167 + uchwyt liny wyżej działa („sukces”). 101x jako uchwyt wyżej: „słup za krótki” -
  prawdopodobnie zmiana karty w panelu gubiła above_pole i podniesioną linę (poprawione: keep_lifted). DO SPRAWDZENIA PRZEZ JANA
  (wtorek): czy 101x się składa; jeśli nie - jak go postawił. Dalej po środzie: izolatory sekcyjne, zasilanie, przęsła naprężenia
  i 0640, uszynienie, półbramki (t_gantry / semi_gantry z .inc 1901).
- 2026-10-26 01:45 (Jan 01:28): przewód ŁAMIE SIĘ na A i B (każdy z własnym odsuwem) - zostaje układ A, B w liście + messenger_from
  (osobnego wpisu `station` nie trzeba; koncepcja „stanowiska” zaakceptowana, nazwa też - gdyby kiedyś przewody miały iść prosto).
  0167: obejma linki 4210 przesuwa się po rurze 6111 pod linę nośną (`across steady cord_clamp messenger 0`, za końcem rury uwaga).
  Uchwyt liny wyżej: `above_pole` w podwieszeniu (mocowania bez mount_max - tymczasowo, słupy za niskie); edytor w panelu łańcucha:
  suwak + „Uchwyt liny wyżej” - wysięgnik samej liny (129x, potem 1002-1015, pasmo A) na tym słupie, lina o tyle wyżej, łańcuch
  bierze linę przez niego w tym punkcie (i tam, gdzie zaznaczony trzymał ją dla innych). Odsuw: pole „±0,5” - suwak -0,50..+0,50
  ze znakiem (rozjazdy; na szlaku niedozwolony).
- 2026-10-26 01:10 (Jan 00:59, zrzut): rozstawione wysięgi pomocnicze 0167 + wysięgnik samej liny w osi słupa między nimi - wysięgnik
  samej liny NIE jest w liście łańcucha: przewody idą prosto A→B, w łańcuchu `messenger_from A M` i `messenger_from B M`. Gdy ten sam
  wysięgnik trzyma linę w dwóch sąsiednich punktach listy, lina w ich punktach = lina M przesunięta wzdłuż łańcucha do ich miejsca
  (na wysokości liny M) - przęsło A–B prosto przez siodło, linki 0167 celują w te punkty (`held_rope`, `held_rope_at`). Jeden
  punkt trzymany (rozstawione na konsoli, test 6b) - po staremu, lina łamie się w M. Edytor: przy zaznaczonym M w łańcuchu między
  dwoma wysięgnikami jego słupa przycisk „Sama lina: przewody prosto obok” (zamienia A, M, B na A, B + messenger_from). Zmiana
  messenger_from / przesunięcie M składa od nowa wysięgniki A i B.
- 2026-10-25 22:01 nowe modele Jana: 6840-01 (mocowanie liny uszynienia grupowego na bramce; sam model = kompletne złożenie
  karty 0807; punkt `line` Z 0,131 nad zerem, model X ±0,07, Y ±0,275, Z −0,041..0,173), 6120-01/02/04/07/08 (Jan przerabia –
  jedno złożenie z wahadełkiem przelotowym do liny), 4690-01 poprawiony (obejmy do Y +0,119). Uszynienie grupowe – nowy temat (po środzie). Jan 22:18: niezależne od sieci, idzie
  tylko po konstrukcjach wsporczych: po słupach 6120 (karta 0805; 6120-01/-02/-04/-07 to kompletne złożenia, punkt `wire` X 0,0596
  Y 0 Z 0,1042; -07 ma tył ze śrubami jako 6120-08), po bramkach 6840 (karta 0807; zero na GÓRZE dźwigara = zero dźwigara +
  wysokość dźwigara 0,90 m z kart; na bramce w dowolnym miejscu, 1–3 sztuki), później 6130 (karta 0806). Jan 22:24: w edytorze
  NOWA ZAKŁADKA „Uszynienie” obok Słupów, Drutów i Bramek (później dopisze się tam LPN). 6120 patrzy w stronę toru; modele
  poprawione (były obrócone o 90°): teraz jak mocowania – X wzdłuż toru (±0,128), słup w +Y, punkt `wire` X 0,0099 Y −0,0497
  Z 0,1042; 6120-08 (tył do -07) Y −0,022..0,293. Jan 22:26: 6120 praktycznie
  zawsze na samej górze słupa – w marginesie 15 cm nad `mount_max` (tam ma być); betony (1701/1711) tego nie mają. Końce lin – zwykłe
  kotwy do słupa (jak przy kotwieniach środkowych); lina i końce są gdzieś w katalogu – szukać po środzie. Wykonania 6120 jak
  mocowania (Jan 22:27): -01 C120–160, -02 C180/200, -04 maszty, -07 dwuteowniki (z tyłem 6120-08).
- **Kolejka PO środzie (Jan, nie ruszać wcześniej):** przęsła samego przewodu jezdnego i podwieszenia mostowe/tunelowe (Jan ma
  papiery), LPN-y, przewody wzmacniające.
- **Na niedzielę 25.10 (Jan 01:05, wyjątek od zakazu nowych tematów): parasole wstawiane z edytora – na zwisach bramek
  i wysięgniki rozstawione.**
  - 2026-10-25 ZROBIONE: parasol z edytora (`umbrella_from`, `catenary_umbrella_spot/place/break` w editormodecatenary.cpp):
    zaznaczony słup albo zwis → „Parasol: wysięgnik do drugiego toru” → LPM przy torze po drugiej stronie; drugi wysięgnik na
    tym samym słupie (punkt i typ skopiowane, odległość z położenia słupa, reszta z panelu), oba wpisy `umbrella parasol_<nazwa>`;
    tor po tej samej stronie odrzucany. „Rozdziel” zdejmuje `umbrella` z obu; usunięcie jednego zdejmuje z drugiego. Scena:
    parasol z jednym wpisem (chwilowo w edytorze) składa się osobno bez komunikatu. NIESKOMPILOWANE w VS (-fsyntax-only).
  - Wysięgniki rozstawione (Jan 25.10 14:25–14:49): dwa wysięgniki na TEN SAM tor, 1,19 m od siebie (konsola 4890-01..04,
    tył z nakrętkami 4890-05 do wyk. 2–4), każdy może trzymać dowolny łańcuch albo samą linę / same przewody; bywa też trzeci
    wysięgnik w osi słupa (sama lina, 1002–1015, 1290–1297), do niego może być parasol. Same przewody: odciągi 0311–0326 +
    mocowania 0361–0372 (jeszcze nie – pytania do Jana o koniec linki i modele). ZROBIONE: `messenger_from <z listy> <trzyma
    linę>` w łańcuchu (edytor: „Linę nośną trzyma”), `spread x y z` w parze `umbrella` (punkt mocowania na konsoli),
    solver: `cantilever_umbrella::spread/console_x/console_parts`, mocowania -06, konsola na rolę (ukośnik, odciąg, wysięg),
    `spread_mounts` (średnie wysokości), `mount 4890-0N console x1 x2 y [back]`, pole `console <nazwa>` – BRAK przypisania
    konsoli do słupów (pytanie do Jana: które wykonanie na jaki słup). Wysięg pomocniczy na razie 4630-06 na 4890; właściwie
    4690 (karta 0519) – Jan zrobi modele. Na 4690 lądują same wysięgi pomocnicze (zdjęcie Jana 25.10 15:15: dwa wysięgniki
    samej liny na konsolach + wysięgi pomocnicze z ramionami na 4690). Wykonania 4690 (Jan 15:50): 1 – słup płaski z
    krawężnikami C120/140/160, 2 – C180/200, 3 – żelbetowy, 4 – kratowy o rozstawie krawężników 600 mm, 5 – wsporniki
    bramek. Konsole 4890 (Jan 15:42): -01 zwykłe ceownikowe, -02 dwuteowe, -03 rodzina 161x, -04 nie wiadomo (bramki?).
    Na zwisach rozstawionych 4890 nie ma (tam tylko 4690).
  - 25.10 15:50 poprawki parasola: dokładniejszy punkt toru najbliżej słupa (nearest_parameter dopracowany wokół najlepszej
    próbki – na długich torach krok był metrowy i drugi wysięgnik szedł krzywo), zaznaczanie wysięgnika po jego ramieniu
    (dwa na jednym słupie), przeciąganie słupa parasola/rozstawionych razem z oboma (`catenary_pair_move`), komunikaty
    o parze tylko przy wczytaniu.
  - Kotwienie środkowe 25.10: góra V na cięciwie liny nośnej (nie nad osią przewodu) i z naciągiem przęsła; ramiona V jako
    sztywna linka (krzywa 3. stopnia, styczne do liny i przewodu, wektory 0,6 odległości – ZAŁOŻENIE z zdjęcia Jana).
- **Przed środą: WSZYSTKO, co dotyczy kotwień (Jan 01:07, „chyba że wody braknie”):** kotwienie samej liny / samych przewodów
  (0405 / 0404, ciężarowe z połówek rozdzielonego) + w łańcuchu „lina kończy się na kotwieniu X, przewód idzie dalej” (koncepcja
  zaakceptowana 01:05, praktyka do sprawdzenia; przęsła samego przewodu dalej – po środzie); sieci Y 36/37 w kotwieniach (Kolprojekt 2010 s. 21–29: stałe 0403/0413/0423
  jak sieć 20, rozdzielone 36: 18/28, 37: 15/28 ciężarów, środkowe z częściami 5505-17/18, 6410-17/18, 9811-7/8, 5120-7/8) i
  obejma dodatkowa przy wysięgnikach teowych w kotwieniu środkowym; do tego kotwienia środkowe 0416 (do dźwigara bramki, 4590)
  i 0418 (jednostronna izolacja) – też kotwienia.
- Jeśli kolega Jana podeśle modele **izolatorów plastikowych do wysięgników** – podmiana w wysięgnikach (wpis podwieszenia ma już
  `insulators plastic`). Kotwień to nie dotyczy.
- MSVC: nie nazywać zmiennych `small`, `near`, `far`, `interface`, `hyper` (makra Windows); /tmp/claude-0/syn.sh ma je dodane.

- **Jan buduje exe z gałęzi `wszystko`** (sieć + bujanie + radio): po każdej zmianie kodu scalić `siec-trakcyjna` do `wszystko` i wypchnąć obie (24.10: zapomniane – Jan zbudował bez `width`, słupy 161x odrzucone).
- **NOWY CZAT: najpierw `ZADANIA.md`** (pełna lista zadań: zrobione / do zrobienia / do potwierdzenia / odłożone,
  stan 2026-10-24; kopia dokumentu Claude Docs „Sieć trakcyjna w exe – lista zadań”), potem `KOTWIENIA.md` (kotwienia:
  mapa kart, części, plan, rzeczy czekające na modele), potem ten plik.
- 2026-10-23/24 KOTWIENIA CIĘŻAROWE (szczegóły w KOTWIENIA.md i ZADANIA.md): `world/catenary_tensioner.*` (solver urządzenia
  23-0461, tablica 0011-1 ze wzoru 13-0011, dźwignia 6406, lina 1:4 4490-01 + ucha 4490-02, stos ciężarów z kolorami i
  obrotem, stan sieci, stare uchwyty 5110 przy drutach zaśniedziałych), `data/traction_tensioners.txt`, test `tt`; wpis
  `anchor … endanchor` + `anchor_start/anchor_end` w `chain` (`catenary_suspension`, `catenary_scene`: temperatura z
  `Global.AirTemperature`, kotwienie na istniejącym słupie `on`, wysokość rolek `height`, łańcuchy do drutów celują w ostatnie
  podwieszenie); edytor: panel kotwienia w panelu łańcucha (strona Druty). Edytor: odsuw na łuku z przechyłką od pochylonej
  osi toru (karta 23-0007), szablony rozjazdów R190 1:6,6 / 1:7,5, R500 1:14, słupy `no_switch` na czerwono przy rozjeździe.
  Gałąź `siec-radio` = sam kod exe sieci i radia (bez bujania/styków, bez md). Jan 24.10 13:24: do złożeń wysięgników uwag
  nie ma. UWAGA przy zapisie na G: most raz zgłosił zapis, a zostawił starą wersję – po każdym zapisie porównać rozmiar
  (zapisywać z NOWEGO folderu w outputs).
- 2026-10-24 po południu: lina urządzenia naprężającego jako bryła proceduralna (rysuje ją przęsło do kotwienia, ruszone OBA
  renderery: `solid.rope`), krążki rolek obracane o przewiniętą linę (4460-01 + 4460-11). Ostatnie G: traction_tensioners.txt
  9126 B (14:25). Exe u Jana jeszcze niezbudowane z tymi zmianami – czeka na jego oględziny.
- 2026-10-24 ok. 15:30 (odcinek 2138; Jan robi modele 5070/5080/5090, mocowania 0455, 6411-01): DŹWIGNIA PRZECHYLONA – w
  `solve_tensioner` dźwignia staje prostopadle do wypadkowej obu łańcuchów (waga z podziału naciągu), uchwyt 4440 idzie wzdłuż
  niej; tylko w płaszczyźnie X-Z urządzenia, do 6 przybliżeń, granica 45°; `tensioner_result::lever_tilt`. ZAZNACZANIE KOTWIENIA
  W OKNIE: `catenary_anchor_shape` (czoło słupa, rolka ruchoma, kolumna ciężarów w układzie scenerii) i `catenary_anchor_chain`
  w catenary_scene; w edytorze `intent_detail::anchor`, `anchor_selected`, `catenary_anchor_hit`, `catenary_chain_show`,
  `catenary_anchor_delete` (wydzielone z przycisku), obrys w `draw_catenary_overlay`, Del usuwa, tłumaczenia pl. Testy: tt, te,
  tsc, tc, tk, sim – OK; editormodecatenary.cpp i catenary_scene.cpp -fsyntax-only (C++20) – OK. Exe NIEZBUDOWANE.
  Testy z danymi uruchamiać z `tests/catenary/data/` jako argumentem (te/tk/tc bez argumentu się wywalają).
- 2026-10-24 ok. 16:00 (odcinek 2138, prośba Jana 14:35): ŁAŃCUCHY – `catenary_insert_at` (słup pod przęsłem → do łańcucha między
  słupy przęsła, kInsertWidth 1,5 m, kInsertEnds 2 m, w pliku łańcucha, tool.last bez zmian), `catenary_chain_end`, `catenary_chain_continue`
  (od końca/początku łańcucha albo nowy łańcuch od słupa; plik narzędzia = plik słupa), ramka `render_catenary_chain_state` (Słupy bez
  zaznaczenia: stan, Zakończ (Esc), Zakotwij tu i zakończ; przy zaznaczonym słupie: Ciągnij (C) – też na Drutach; przycisk odkłada
  przez `continue_pending` do następnej klatki), `catenary_on_key`: Esc (najpierw rozwieszanie/kotwienie, potem łańcuch), C. Bez testu
  edytora (logika w klasie edytora) – tylko -fsyntax-only. Do sprawdzenia przez Jana w grze.
- 2026-10-24 ok. 15:10: IZOLATOR ROLKOWY ESN-2025 w kotwieniu (model `esn_2025`, hole_1 0,6004): `messenger_old`/`contact_old` w
  traction_tensioners.txt, `tensioner_input::old_messenger/old_contact`, `anchor::insulators` (zapis/odczyt), lista „Izolatory” w panelu
  kotwienia. Na G: traction_tensioners.txt 9593 B (sprawdzone po zapisie). Most do G:\Maszyna2510\data i models\siec_trakcyjna\components
  przyznany w tej sesji.
- 2026-10-24 ok. 15:30: PROWADNICA 5070 / PIERŚCIEŃ 5080 – modele od Jana (punkty w ZADANIA.md), solver: `guide`/`ring … turn` w urządzeniu,
  `tensioner_result::guide_mount/guide_end` pod wsporniki 0455; w danych zakomentowane do odpowiedzi Jana (geometria się nie mieści).
  G: traction_tensioners.txt 10222 B.
- 2026-10-24 ok. 16:30: UCHWYTY 5100 wokół 4450 włączone (`brackets`, `pivot`), `width` słupa (wzdłuż toru) w traction_supports.txt i
  `cantilever_pole::width`; czoło kotwienia od połowy szerokości. G: traction_supports.txt 40527 B, traction_tensioners.txt 11389 B.
  UWAGA: stare exe nie zna klucza `width` w słupie – przed uruchomieniem z nowymi danymi zbudować exe z gałęzi.

- 2026-10-23 02:40: `traction_SKB70-C.txt` (kod 5, Djp100 953, lina LB70 1165, hk 1,30, tablica 5) + `wire LB70 0.630 0` w traction_tables.txt (70 CuSi; 625–635 kg/km – użytkownik z internetu; zgodne z ~8,9 g/m na mm² lin Cu). Na G: wgrane. YC120-2C / YC95-2C dopisane 02:50 (decyzja użytkownika: krótka Y 10 m od 50 m; tablica 11, Y 245 daN, kod 0 – w 13-0002 „—”). Wszystkie 15 symboli z traction_layout.txt mają teraz definicje. Głowacki „Sieci trakcyjne” (E:\SYF\INNE\PDF\PDF Kolej, skan bez tekstu, 446 s., strona książki = strona PDF + 9): s. 368–369 – Y krótka 10 m na 2 wieszaki, długa 14 m na 4 wieszaki, linka 25 mm² Cu twarda 200–350 daN; s. 378 – parametry sieci do dużych prędkości (Y 10–16 m, zwis wstępny 1/1000 rozpiętości). Propozycja do potwierdzenia: YC = krótka Y 10 m od 50 m (13-0016-4).
- 2026-10-23 02:30 (użytkownik 01:49) BRAMKA TRZYMANA OD TORU: przy włączonym „Pierwszy słup od toru” przeciąganie bramki prowadzi jej pierwszy słup wzdłuż toru w odległości osi z początku przeciągania (`catenary_along_track`: z torów w pobliżu ten, od którego punkt jest najbliżej tej odległości – działa też przez złącza torów; za końcem toru albo >10 m w bok – ruch swobodny). Pole „Lico od osi toru” przy zaznaczonej bramce pokazuje odległość jej 1. słupa i zmienia ją (przesunięcie prostopadle do toru, cofanie jednym krokiem); pola „Słup k: lico…” usunięte. Obrót i „prostopadle” – wokół 1. słupa (przy bramce wieloprzęsłowej: 1. słup przęsła o najniższym numerze), wszystkie przęsła jednym kątem. W sieci: bez kropek na końcach torów, bez dalekich torów (Global.editor_tracks tylko w Torach), tor pod kursorem tylko do 1,5 km od kamery.
- 2026-10-23 02:10 TYPY SIECI ZE STAREGO KATALOGU (kolprojekt1.pdf s. 11, karta 13-0002, wyd. 1978; użytkownik: zwisu liny ręcznie NIE ustawiamy – wynika z naciągu): dopisane `traction_C95-2C.txt` (kod 4, L95 1267, 2×637, tablica 1 jak C120-2C), `traction_YpC120-2C.txt` (kod 1, L120 1428, 2×981, Y L25 196 daN, Ly 14,0 m od 36 m wg 13-0014-1, tablica 11 = 13-0010-11 „sieć skompensowana dwudrutowa”), `traction_YpC95-2C.txt` (kod 2, L95 1216, 2×981, Y jak wyżej, 13-0014-2). Zostały: YC120-2C / YC95-2C (13-0002: 1373 / 1267, 2×717 / 2×637, Y 25Cu 245 daN; Y od 50 m wg 13-0016-4, ale DŁUGOŚCI Y w katalogu nie znalazłem) i SKB70-C (70 CuSi 1165, 1×100 Cu 953, hk 1,30, tablica 5 – brak masy liny 70 CuSi w traction_tables.txt). Wątpliwość: 13-0010-11 to „sieć skompensowana dwudrutowa”, a C120-2C/C95-2C to „sieć skompensowana 3,4” (13-0015-3) – możliwe, że też powinny mieć tablicę 11, nie 1 (13-0010-1 „sieci dwudrutowej”). Mapa stron kolprojekt1: s. 15–17 tablice rozstawu 13-0010-1/-5/-11, s. 20–27 długości wieszaków 13-0013-5…13-0015-5, s. 28–29 wykresy Y 13-0016-1/-4.
- 2026-10-23 01:45 (zgłoszenia użytkownika 01:02; użytkownik: edycja wysięgnika na słupie bramki DZIAŁA – „przestawiał nie to”, mocowania do słupa bramki pasują po poprawce depth = 2·offset):
  - SIEĆ TRAKCYJNA = OSOBNE POLE PRACY (F6, `work_area::catenary`, ikona `work_catenary`), obok Tory/Drogi/Teren. Technicznie to dalej zakładka torów `track_tab::catenary` (current_work_area: okno torów + ta zakładka = sieć); z Torów zniknął przycisk Sieć (klawisz N dalej przełącza). Strony w pasku narzędzi: Słupy / Bramki / Druty (`tool.page`, ikony `catenary`, `gantry`, `wires` dorysowane w editor/icons/editor_icons.py, png przegenerowany). Okno opcji ma tytuł „Sieć trakcyjna”, bez szukania torów. Ustawienia wysięgnika wydzielone do `render_catenary_cantilever_ui()` (strona Słupy; na stronie Bramki w sekcji „Wysięgniki” bez wyboru słupa i lica). Strona Druty: łańcuch + „Rozwieś druty”. Na stronie Druty klik przy torze nic nie stawia, na Bramkach tylko przy zaznaczonej bramce. Zaznaczenie bramki → strona Bramki, przęsła → Druty. RUSZONY editormode.h i editoruilayer.h (pełniejsza przebudowa).
  - BRAMKA W ODLEGŁOŚCI OD TORU: „Pierwszy słup od toru” + lico od osi (domyślnie 2,50) – pierwszy klik przyciąga słup licem na tę odległość od osi toru pod kursorem; po postawieniu status podaje odległość drugiego słupa. Przy zaznaczonej bramce „Słup k: lico od osi toru” – przeciąganie przesuwa całą bramkę (przęsła, zwisy, wysięgniki) prostopadle do najbliższego toru, cofanie jednym krokiem (`shift_group`). Lico = odległość osi − offset słupa (jak dźwigar).
  - Typy sieci tylko liniami: w traction_layout.txt jest 15 symboli, plików traction_<symbol>.txt brakuje dla C95-2C, YpC120-2C, YpC95-2C, YC120-2C, YC95-2C, SKB70-C (bez definicji przęsło rysuje się liniami). Potrzebne dane z kart (przewody, naciągi, hk, tablica wieszaków) – zapytano użytkownika.
  - Zwis liny nośnej: wynika z naciągu (catenary_tension), ciężaru przewodów i rozpiętości – nie ma osobnego ustawienia; ewentualna zmiana naciągu na łańcuch to nowa funkcja – zapytano.
  - „Na zmianę” (odsuw do/od słupa) – w kodzie działa przy stawianiu NOWYCH słupów (catenary_propose_toward po catenary_place); na łuku (R < 4000 m albo „Karty dla: łuk”) odsuw zawsze na zewnątrz. Zapytano, gdzie użytkownik to sprawdzał.
- 2026-10-22 23:00 ZROBIONE (zgłoszenia użytkownika 22:01/22:03, kod tylko w editormodecatenary.h/.cpp + editor_pl.po; NIESKOMPILOWANE w VS, tylko -fsyntax-only):
  - „Rozwieś druty do innego słupa” przy zaznaczonym słupie (`connect_from`, `catenary_connect`): kolejne LPM na słupy dokładają przęsła – do końca łańcucha słupa, nowy łańcuch z dwóch, albo sklejenie dwóch łańcuchów w jeden (drugi usuwany; parametry zostają z pierwszego). Słup w środku łańcucha → komunikat. Cofanie jedną grupą. Esc nie kończy – przycisk „Zakończ rozwieszanie”, undo i usunięcie kończą.
  - Wybrane mocowanie (dolne/górne) już NIE jest nadpisywane przez „Następne przęsło / Pojedynczy element od słupa k” (wcześniej brało `gantry->high` zaznaczonej bramki).
  - Drugi słup bramki idzie za pierwszym, dopóki użytkownik sam go nie zmieni (`mast_second_own`).
  - Przy zaznaczonej bramce „Dźwigar tej bramki: dolne/górne mocowanie” – zmiana na miejscu z cofaniem; zwisy na dźwigarze przewieszane na nowy poziom z doborem najkrótszego zwisu, który sięga (jak przy wstawianiu); wysięgniki na słupach składają się same (catenary_gantry_update).
- DO ZROBIENIA JUTRO (z tych samych zgłoszeń):
  1. [ZROBIONE 22:35, użytkownik: brakuje W STRONĘ TORU] synteza słupa z masztu: depth = 2·offset (jak ściana w gantry_beam_ends), nie length. Do sprawdzenia w grze. Dawny opis: Mocowania wysięgnika nie trafiają w słup bramki, brakuje 10–20 cm. HIPOTEZA (niesprawdzona, zapytać użytkownika o kierunek – w stronę toru czy wzdłuż toru): w `catenary_on_mast` i przy syntezie słupa z masztu (`catenary_cantilever.cpp`, pole.depth = mast.length = 0,600) ściana słupa w stronę toru liczona jest jako oś + 0,30 m. Ale `gantry_beam_ends` traktuje `offset` (0,121 ≈ width/2 dla 3031, 0,071 dla 3032 o width 0,140) jako odległość osi słupa od ściany WZDŁUŻ DŹWIGARA – czyli wymiarem wzdłuż dźwigara byłby `width` (0,24), a nie `length` (0,60). Różnica 0,30 − 0,12 = 0,18 m = zgłoszone 10–20 cm. Druga możliwość: belka przesunięta wzdłuż toru o offset (jak mówi komentarz w traction_supports.txt) i mocowania wysięgnika też – wtedy wysięgnik trzeba przesunąć wzdłuż toru o offset. Rozstrzygnąć z $e_ tagów w .inc słupów 3031/3111 albo pytaniem.
  2. [użytkownik 22:29: przy edycji NIC się nie dzieje, bez komunikatu] Ścieżka: render (ok. linia 1660 editormodecatenary.cpp, `own->gantry` → catenary_compose(..., current->pole_type) → catenary_apply → catenary_scene_update → reassemble). Sprawdzić po kolei: czy `changed` w ogóle przychodzi (kontrolki), czy catenary_spot_of zwraca spot, czy spot.card != 0 (status!), czy scene_update/assemble dla słupa gantry nie bierze punktów z bramki zamiast z data. TEST DOPISANY (te, 22:45): na poziomie sceny edycja działa (20 części → 20, at przesunięte) – błąd jest w edytorze (zaznaczenie / panel / spot), nie w scenie. Zapytano użytkownika, czy po kliknięciu panel pokazuje „Karta … A = …” tego wysięgnika. Dawniej: Najlepiej dopisać test w test_editor.cpp: postaw wysięgnik na słupie bramki, zmień stagger, compose+update, sprawdź at[]. Wysięgniki już postawione na słupie bramki „nie edytują się” – w kodzie ścieżka jest (render: `own->gantry` → compose z odległością słupa), przyczyny nie widać w czytaniu. Zapytać, co dokładnie się dzieje (nie zaznacza? zaznacza, a suwaki nic? komunikat w pasku?).
  3. Po teście: czy „Rozwieś druty” ma też kończyć się Esc / PPM.
- 2026-10-22 22:30 PIERWSZA KONWERSJA SCENERII: `scenery\l61\siec\cze.scm` (Częstochowa, Rainsted, szablony siec_trakcyjna_ph) → NOWE pliki na G: `l61\siec\cze_nowa.scm` (przekonwertowane includy zakomentowane `//conv`, przęsła z `type`, dyrektywa `catenary` na początku) i `l61\siec\cze_nowa_siec.scm` (1021 podwieszeń: słupy 1613-11 / 1701, karty 11xx, wszystkie bez uwag solvera; słupy odsunięte średnio 4 cm, max 10 cm), łańcuch includów `l61\l61_siec_nowa.scm`, `l61\l61_nowa.scm`, scenariusz `lk61_dev_siec.scn`. Oryginały nietknięte. 28 słupów z A ≈ 3,6–4,9 m bez karty w 11xx – zostały po staremu. Przęsła: 1193 × YC120-2C150 (Wires 3/4), 1098 × C95-C (Wires 2), końce lin wyrównane do kart (2016). Decyzje użytkownika (21:44): YC120-2C150 i C95-C, hk do karty chyba że bardzo odbiega, łapki lekkie gdzie się da, słupy wszędzie „na równię” (1613), bramek na razie nie ruszać. Narzędzia: `tests/catenary/konwersja/` (README) + `conv_pick` (build.sh). Przewód w tej scenerii wisi 5,25 m nad główką szyny. UWAGA: dyrektywa `catenary` NIE uwzględnia `origin` – plik sieci ma współrzędne bezwzględne (origin -16000 0 0 z lk61_dev.scn doliczony). Tekstury słupów 161x są w modelu na sztywno (gray new) – sts1 „white old” wymaga wersji modelu z teksturą wymienną i obsługi skórki słupa.
- 2026-10-22 22:00: `below_beam` 0,15 m POTWIERDZONE (użytkownik: wyżej się nie spotkał, czub wysięgnika i tak wystaje ponad mocowanie). Edytor: „Własna wysokość konstrukcyjna” + suwak hk (0,25–2,50) – lina nośna nad przewodem na podanej hk zamiast z karty (data.rope), mocowanie odciągu idzie za liną (solver jak dotąd), przy zaznaczonym słupie hk odczytywana z wpisu (własna, gdy różni się od karty).
- 2026-10-22 21:50 (użytkownik 21:23): wysokość słupa 8,2 / 7,8 / 7,4 m = szlak / równia stacyjna / peron (PRAWDOPODOBNIE) – 1665/1611 szlak, 1666/1613 równia, 1667/1614 peron; grupy słupów w traction_catalog.txt rozdzielone wg tego. Betonowe (1701, przyszłe 1711) tej zależności nie mają.
- 2026-10-22 21:45 POJEDYNCZE ELEMENTY DŹWIGARA (użytkownik 21:13): boczne 3017–3025 (pliki w G:\Maszyna2510; na Pulpicie ich nie było) i 1910-1/-2 (półbramki) jako `beam … single` w traction_supports.txt (span = $e_W, długość od ściany słupa; zero modelu jak w E). Z jednej strony mocowanie do słupa przelotowego, z drugiej do konsoli. W pliku sieci: `gantry … mast <słup> x y z tip x y z` (masts[1] puste). Element na słupie wspólnym z przęsłem – słup stawia przęsło; element na słupie końcowym → błąd w logu; przęsło z dwoma słupami i elementem single (albo odwrotnie) → błąd. Edytor: „Postaw pojedynczy element dźwigara” (LPM słup, LPM kierunek – element najbliższy długości) i przy zaznaczonym przęśle „Pojedynczy element od słupa 1/2”; obrót/prostopadle wokół słupa; listy dźwigarów rozdzielone (single / zwykłe). Środkowe 3011–3014 (tylko do konsoli regulacyjnych) i składanie bramek > 34,9 m z klocków – później, tryb ekspert, po eksporcie konsol. 1910 do słupów 1901 – wpis `mast` 1901 dopisze użytkownik.
- 2026-10-22 21:15 (użytkownik 21:05): miejsca słupów bramek z komentarzy .inc: 3111/3121 perony, 3112/3122 równia stacyjna, 3113/3123 szlak (31x1–31x3: jeden / dwa fundamenty palowe). 303x: dopisek -1…-4 = głowica fundamentu 25 / 54 / 110 / 170 cm; PRAWDOPODOBNIE -1 szlak, -2 równia, -3/-4 perony wg wysokości peronu – użytkownik sprawdzi w starym Kolprojekcie. Miejsca zwykłych słupów (1701, 166x, 161x) – dalej nieznane. 07xx = podwieszenia dla niestandardowych hk (niskie i wysokie); opisy rodzin użytkownik dośle. Słupy bramek są w traction_catalog.txt (polegroup), lista słupów bramek w edytorze pogrupowana, z dopiskiem przelotowy/końcowy.
- 2026-10-22 21:30: BRAMKI WIELOPRZĘSŁOWE (użytkownik 20:57: bramki są modułowe – słupy końcowe kończą, przelotowe mogą kończyć albo być w środku; słup – dźwigar E – słup – dźwigar – … jak na zdjęciu stacji). Zapis bez zmian: każde przęsło to osobny wpis `gantry` (dwa słupy, dźwigar), przęsła stykają się na WSPÓLNYM SŁUPIE = ten sam punkt (w planie do 0,05 m). Model wspólnego słupa stawia przęsło o najniższym numerze (`mast_shared_earlier`); zmiana/usunięcie przęsła składa od nowa przęsła przy jego starych i nowych słupach (`reassemble_gantry_neighbours`); słup końcowy z dźwigarami z obu stron → błąd w logu. Edytor: przy zaznaczonym przęśle „Następne przęsło od słupa 1/2” (tylko słup przelotowy, wolny z drugiej strony) – następny klik stawia słup w linii przęsła, dźwigar najbliższy odległości; przeciąganie przesuwa całą bramkę (wszystkie przęsła, zwisy, wysięgniki na słupach), obrót / prostopadle – całą bramkę wokół jej środka, zmiana dźwigara/słupów – przęsła za przesuniętym słupem jadą za nim. Test `te`: wspólny słup stawiany raz, po usunięciu przęsła przejmuje go sąsiednie. NIE ZROBIONE: wysokość wspólnego słupa zmieniana w jednym przęśle nie idzie do sąsiedniego.
- DO ZROBIENIA (użytkownik 20:57): pojedyncze elementy dźwigara 30xx (3011–3014 „środkowe”, 3021–3025 „boczne”; użytkownik napisał „3017–3025”) przypinane do JEDNEGO słupa przelotowego albo do słupa półbramki `slup_new_1901`, dedykowane dźwigary zewnętrzne 1910 (półbramki) – czekają na odpowiedzi: punkt zera modeli, strona, poziom, czym różnią się środkowe od bocznych, wymiary i prześwit słupa 1901 (jego .inc bez tagów).
- 2026-10-22 21:05: NA G: (przez most, sprawdzone md5 po zapisie, CRLF): `data\traction_supports.txt` 50b4618660b3a091a0a7f247d17429e0 (słupy bramek z mocowaniami), NOWY `data\traction_catalog.txt` 4b52709d45d24c16f73aa475a9dbb791. Most do G:\Maszyna2510\data i C:\Users\jan_c\Desktop\scenery\siec_trakcyjna działa (device_stage_files / device_commit_files) – zamiast folderów w outputs. CZEKA NA UŻYTKOWNIKA: (1) dźwigary 30xx (3011–3014 „środkowe”, 3021–3025 „boczne”, `$e_W` = długość) – czy to dźwigary kolejnych przęseł bramki wieloprzęsłowej (słupy przelotowe 3031/3033… w środku), czy segmenty jednego dźwigara; (2) miejsce słupów (szlak / stacja / peron) dla grup słupów; (3) tytuły (?) w traction_catalog.txt.
- 2026-10-22 22:00: OPISANY KATALOG KONSTRUKCJI dla edytora – NOWY, RĘCZNY `data/traction_catalog.txt` (CRLF na G:, UTF-8 z polskimi znakami w tytułach): kategorie (przelotowe / przęsła naprężenia i przerwy / sama lina / zwrotnicowe / specjalne) → grupy (to wybiera użytkownik: np. rurowe przechylne 11xx, teowniki przechylne sieć 1,2 011x) → rodziny (dobierane same z łuku/prostej i odsuwu do/od słupa, albo wybrane) → karta z pasma A (albo wybrana). Grupa ma `execution user` (wykonanie z listy z opisami `exec`) albo `reach` (teowniki: wykonanie z pasma A). Grupy słupów (`polegroup`: fundament piles/cast, miejsce line/station/platform – MIEJSCA NIEZNANE, do uzupełnienia przez użytkownika). Kod: `world/catenary_catalog.h/.cpp` (parser, `pick_card`), `catenary_scene_structures()`, panel edytora `render_catenary_catalog_ui` (Rodzaj, Grupa z opisem, Rodzina, Karta, Wykonanie), lista słupów pogrupowana. Bez pliku – edytor dobiera po staremu (11xx/12xx). TEOWNIKI SĄ TERAZ DO WSTAWIANIA (grupy t_tee*, n_tee*, m_tee, w_tee, s_tee*). Test `tk` (build.sh): każda karta z traction_cantilevers.txt w jakiejś rodzinie, każdy słup w grupie, dobór 1111-3 / 114x / 0111 wyk. 2 / 0122 wyk. 5 / 1032. Tytuły z (?) to odczytanie z danych, nie z katalogu – do sprawdzenia (m.in. przeznaczenie 07xx, 120x jako „zerowe”, 105x/125x/127x, 106x/108x, prosta/łuk w 012x–016x, 09xx). Obrazki wysięgników: klucz `image` w rodzinie już czytany, w panelu jeszcze nic nie pokazuje.
- 2026-10-22 21:10: WYSIĘGNIKI WPROST NA SŁUPACH BRAMEK. Wpis `mast` w traction_supports.txt dostał `strut/stay/steady <mocowanie>` (wszystkie słupy 30xx/31xx: 4610-04/4620-04/4630-04 – karta 53-0501 wyk. 04) i opcjonalne `below_beam <m>` (odstęp najwyższej osi śrub od spodu dźwigara, domyślnie 0,15 – ZAŁOŻENIE do potwierdzenia). Słup bramki z mocowaniami jest też słupem dla wysięgników pod tą samą nazwą (`cantilever_pole::gantry` = true): głębokość = length (0,6, wzdłuż dźwigara), modelu nie stawia (stawia bramka), mount_max liczy sceneria wg poziomu bramki, na której słup stoi (`gantry_at_mast`: słup tej nazwy w punkcie bramki do 0,10 m; brak bramki → dolny poziom i uwaga). Zmiana bramki (np. poziom) składa od nowa wysięgniki na jej słupach. Edytor: przy zaznaczonej bramce wybór „Na zwisach” / „Na słupach bramki”; na słupach: LPM przy torze → słup bramki po tej stronie, punkt przesunięty po torze do słupa, karta z odległości czoła słupa; suwaki i kopiowanie nie przesuwają słupa; przeciąganie bramki zabiera wysięgniki z jej słupów. Słupy bramek nie ma na liście zwykłych słupów. Solver (drut 5,6, środek pasm): 3031-1 dźwigar dolny (mount_max 7,20) 324/708/4, górny (7,60) 961/71/4; 3033-1 1005/27/4 i 1005/31/0 – reszta słupów bez zmian (1701 387/645/4, 1665 1023/13/0, 1666 983/49/4, 1667 365/667/4, 161x jak 166x). Test `te`: wysięgnik na 3031-1 (karta 1111, oś śrub odciągu 7,50 przy dźwigarze 7,75). Dane: traction_supports.txt (słupy bramek) – na G: podmienić.
- 2026-10-22 20:35: ZŁOŻENIE Z TERENU (użytkownik, zdjęcie): przęsło naprężenia na jednym słupie kratowym, wszystko po jednej stronie – u góry uchwyty liny nośnej (odciągi samej liny), niżej klasyczny wysięgnik „zerowy” (do przęsła naprężenia) i konsola wysięgników rozstawionych z drążkami i łapkami odciągowymi przypiętymi swoimi linkami do lin nośnych; razem 5 punktów mocowania drutów/lin. Przęsło przez zerówkę ma linę podwieszoną w tym samym miejscu, drugie (przez górny wysięgnik samej liny) przechodzi przez dwa punkty odciągów w konsoli rozstawionych. Do obsłużenia: kilka podwieszeń na jednym słupie po tej samej stronie (dziś tylko parasol – dwie strony) i wspólne mocowania/konsola 4890.
- 2026-10-22 20:40: JEDNORAZOWA PEŁNA PRZEBUDOWA (zgoda użytkownika: zasada „nie ruszać .h” była na siłę). Narzędzie sieci w edytorze wyjęte z `application/editormode.h` (wciągany przez ~21 plików) do NOWEGO `application/editormodecatenary.h`: struktura `catenary_editor` (stan `m_catenary`, typy `catenary_spot`/`catenary_change`/`catenary_tool`, wszystkie metody), przyjaciel `editor_mode`, do edytora sięga przez `e.` (np. `e.m_hover`, `e.cursor_level`). W `editormode.h` zostały tylko stałe zaczepy (`catenary_scan/intent/press/release/dragging/drag_update/draw_catenary_overlay/render_catenary_ui/delete_selected/undo/on_key/mode_name/key_hints`), wskaźnik `m_catenary_editor` i jeden rodzaj intencji `track_intent::kind::catenary` z polem `detail` (`catenary_editor::intent_detail`). `editormode.h` nie wciąga już `catenary_suspension.h` ani `catenary_cantilever.h`. ZASADA OD TERAZ: zmiany narzędzia sieci (nowe pola, metody, panele) tylko w editormodecatenary.h/.cpp – przebudowa jednego pliku; `editormode.h`, `Traction.h`, `Globals.h` ruszać tylko, gdy naprawdę trzeba (nowy zaczep). Sprawdzenie składni pełnych plików exe jest tu możliwe: submoduły ref/glm, ref/glfw, ref/json + nagłówki z ref/ (skrypt: g++ -fsyntax-only z -I jak w CMake, -Dnear= -Dfar=, -include stdafx.h); pliki wciągające editormode.h sprawdzać po 1–2 naraz (pamięć).
- 2026-10-22 20:40: POPRAWIONY BŁĄD przęseł łańcuchów (linie i bryły naraz): kształt przęsła zależy od sąsiadów (wspólne linki Y), a linie liczyły się raz przy tworzeniu, bryły przy pierwszym podejściu kamery – po dodaniu/usunięciu sąsiedniego przęsła w edytorze zostawały policzone dla starych sąsiadów i rozjeżdżały się. Nowe `catenary_span_refresh` (linie od nowa przez Replace, bryły zwolnione) wołane dla sąsiadów w `catenary_span_create`/`_delete`; `catenary_span_release` zwalnia geometrię usuwanego przęsła. Do potwierdzenia przez użytkownika w symulatorze.
- 2026-10-22 20:30: ZŁOŻENIA Z TERENU do rozpoznania przy porządkowaniu katalogu (zdjęcia od użytkownika): (1) 108x na łuku (ukośnik z dołu do liny, poziomy odciąg do ukośnika, wysięg od ukośnika za drut, ramię wraca do słupa, linka od liny do końca wysięgu) – jest w danych; (2) słup kratowy: u góry odciąg samej liny nośnej, pod nim długi nieprzechylny wysięgnik z łapką na lince (może 125x/127x/1250/1270 – nie wiadomo, karta nieznana); (3) użytkownik: w starszych rurowych górne odciągi często mocno pochylone (nagminne na PKP) – wziąć pod uwagę przy zakresie mocowania odciągu.
- KOLEJNOŚĆ (użytkownik 2026-10-22): błąd wyświetlania → wysięgniki na słupach bramek (słupy bramek jak słupy sieci, przynajmniej te z wysięgnikami) → teowniki do wstawiania w edytorze → katalog konstrukcji w kategoriach (podwieszenia liny nośnej, przęsła naprężenia, zwrotnicowe…; słupy: fundament palowy/wylewany, szlak / równia stacyjna / peron; docelowo obrazki wysięgników) → dźwigary środkowe i bramki wieloprzęsłowe.

## Stan poprzedni – 2026-10-18 22:05 (TEOWNIKI – komplet kart w danych)

- 2026-10-22 00:10: BŁĄD (użytkownik) – przęsła łańcuchów zrobione w edytorze: linie (GL_LINES) i bryły widoczne naraz cały czas; przęsła z .scn tego nie mają. Do sprawdzenia: Render_Alpha(TTraction) w opengl33renderer.cpp rysuje m_geometry ZAWSZE i bryły z bliska (catenary_span_solid) – sprawdzić, czym różni się przęsło z catenary_span_create (Link=true: create_geometry od razu w banku sekcji, insert_and_register bez scene::Groups, brak Layers) od wczytanego; może linie stare z poprzedniego przęsła po rebuild_span (fragment w banku sekcji nie zwalniany), może brak przypisania typu (catenary_span_assign) przy przebudowie. Poprosić o zrzut z bliska i z daleka.
- 2026-10-22 00:05: DO ZROBIENIA (użytkownik) – zygzak przy słupach po różnych stronach toru. Zygzak dotyczy położenia drutu względem osi toru (raz w prawo, raz w lewo), a nie „do słupa / od słupa”. Słupy po tej samej stronie: krótki–długi–krótki–długi; słup po drugiej stronie niż poprzedni dostaje to samo co poprzedni (np. słupy naprzemiennie po obu stronach: krótki–krótki–krótki). W `catenary_propose_toward` liczyć po stronie drutu (toward × side słupa), reguła 3 z rzędu bez zmian. W rzeczywistości rzadkie, niski priorytet.
- 2026-10-22 00:00: NASTĘPNE (użytkownik): wysięgniki mocowane wprost do słupów bramek – mocowania wyk. 04 (karta 53-0501: „słupy bramek i słupy przestrzenne o rozstawie 400x600”), wyk. 05 = zwisy bramek/półbramek (już w danych). Pomysł: słupy bramek jako dodatkowe wpisy `pole` (głębokość w stronę toru z wymiarów słupa po obrocie: 0,6 m wzdłuż toru, szerokość W wzdłuż dźwigara), mocowania 4610-04/4620-04/4630-04, model bez wstawiania (słup stawia bramka) – do ustalenia z użytkownikiem. Stan bramek: BRAMKI.md. Użytkownik testuje bramki w edytorze (obrót słupów o 90°, rozstaw numer−0,20+offsety) – czekać na jego uwagi.
- 2026-10-22 01:30: BRAMKI – mast/beam/zwisy 4850 w traction_supports.txt, wpis `gantry` w pliku sieci, edytor: stawianie bramki i zwisów z wysięgnikami. Opis: BRAMKI.md „Zrobione 2026-10-22”. G: traction_supports.txt md5 6cca8bc277bc6bc22f2c0bdd75624e91.
- 2026-10-22 00:30: ŁAŃCUCHY – nowy wpis `chain` w pliku sieci (przęsła TTraction od podwieszenia do podwieszenia, robione przez exe), edytor: stawianie łańcuchowe z zygzakiem, edycja całego łańcucha (typ, materiał, stan, zasilanie), kopiowanie ustawień na sąsiednie słupy. Opis: KONCEPCJA_EDYTOR.md „Łańcuchy”. Przęsła: `catenary_span_create/delete` w world/catenary_scene_objects.cpp. Wcześniej tego dnia: MSVC nie przełknął zmiennej `near` (makro windef.h) – przy sprawdzaniu składni podstawiać -Dnear= -Dfar=. Testy: te (z łańcuchami), tc, tsc – OK.
- 2026-10-21 23:00: EDYTOR – tryb „Sieć trakcyjna” (Tory, klawisz N): stawianie słupów z wysięgnikami klikiem przy torze, dobór karty z pasma A, suwaki na żywo dla zaznaczonego, sprawdzanie rozpiętości przęseł z tablic katalogu. Opis: KONCEPCJA_EDYTOR.md, sekcja „Zrobione 2026-10-21 wieczór”. Nowe: `world/catenary_layout.*` (tablice, dobór dziesiątki karty), `world/catenary_scene_objects.cpp` (odpinanie/usuwanie części), API edytora w `catenary_scene.h` (add/update/remove/restore/probe/save), `catenary::write_suspension`, `application/editormodecatenary.cpp`, ikona `catenary`, tłumaczenia pl, `data/traction_layout.txt` (RĘCZNY, CRLF na G:). Test `te` (build.sh) – wszystko OK; pozostałe testy bez zmian. Pełnej kompilacji exe tu nie ma (sprawdzone -fsyntax-only wszystkich zmienionych plików) – pierwsza kompilacja u użytkownika. ZASADA użytkownika: żadnych automatów rozstawiających/drutujących, słupy stawia użytkownik według podkładu, edytor tylko dobiera i sprawdza.
- 2026-10-21 21:35: mount_max 161x = wierzch − 0,15 m POTWIERDZONE przez użytkownika. `td_wys.scm`: szerokości 1611 wymieszane losowo (seed 161): -11 ×11, -11-1 ×9, -12 ×8, -13 ×16, -14 ×13, -15 ×12; test sceny 69/69, 1656 części, zero błędów. G: md5 td_wys.scm d65a5dd8bf6caa9540c55389610cf35b, traction_supports.txt d17c2efdbc2214601cec057d168f4b64 (td_wys.scn bez zmian).
- 2026-10-21 21:30: SŁUPY KRATOWE 161x w `data/traction_supports.txt` (16 wpisów: 1611/1613 -11, -11-1, -12…-15; 1614 -11, -11-1, -12, -13; 1617 pominięty – fundament wylewany, na razie nie). Wierzch 8,2 / 7,8 / 7,4 m (z modeli), length = wierzch. Kratownica węższym bokiem wzdłuż toru, depth = większy wymiar (użytkownik): -11/-11-1 (C120/C120E) 0,20 u góry → 0,30 u podstawy, -12…-15 (C140E–C200E) 0,23 → 0,33. Pale (użytkownik): -11, -11-1 → 1491-01; -12, -13 → 1492-01; -14, -15 → 1493-01. Mocowania wg karty 53-0501: wyk. 10 dla C 120–140 (-11, -11-1, -12), części -08 dla C 160–200 (-13…-15). ZAŁOŻENIE: mount_max = wierzch − 0,15 m (jak 166x) – do potwierdzenia. Solver (drut 5,6, środek pasma): 1611-xx 1023/13/0 (= 1665), 1613-xx 983/49/4 (= 1666), 1614-xx 365/667/4 (= 1667). SCENERIA `td_wys` przerobiona na bazie td_wys25 (na życzenie użytkownika): przęsła `type 2C120-2C-4`, stan drutów 0, `td_wys.scm` = td_wys25.scm bez `insulators 25`, słupy 1665 → 1611-11 (wszędzie ten sam typ). Test sceny (atrapa): 69/69 wysięgników, 1656 części, zero błędów. Na G: stare pliki z 13.10 jako `td_wys_1013.scn.bak` / `.scm.bak`. G: md5 traction_supports.txt 848cbbe5fd280dae4c4144fac980ba11 (CRLF), td_wys.scn 13ba86dbf8ad380939b5588a3d61ad0d, td_wys.scm d18dc0982a474c56a581e1f0460f3dac. Modele 161x (eksport 21.10) mają jeden submodel bez LOD-ów i teksturę na sztywno `siec_trakcyjna\161x_new_gray` (6 wariantów .mat: new/used/old × gray/white).
- 2026-10-21 01:55: NOWY `BRAMKI.md` – przeczytane pliki `scenery/siec_trakcyjna/` (słupy bramek, dźwigary, zwisy, półbramki; `bramki/` nieaktualne): tagi `//$e_...` z parametrami do składania i lista pytań przed kodem. Następny duży temat po słupach: bramki z klocków w edytorze.
- 2026-10-21 01:50: ROZSZERZANIE.md i nagłówek traction_supports.txt bez imion ("użytkownik", "autor modelu"). PRZED MERGE DO MASTERA (ustalone z użytkownikiem): wyczyścić imiona i ścieżki prywatne z komentarzy w world/catenary_* (ok. 10), w danych i generatorze (ok. 150); zdecydować, czy PRZEKAZANIE.md w ogóle idzie do mastera.
- 2026-10-21 01:45: NOWY `ROZSZERZANIE.md` – instrukcja: co zmieniać gdzie (generator / traction_supports / C++), zasady, które już się zemściły, sprawdzenie przed commitem, dostarczenie. CZYTAĆ przed dokładaniem części, kart i słupów.
- 2026-10-21 01:35: PODZIAŁ DANYCH (Jan): słupy (`pole`) i mocowania do słupów (`mount`) przeniesione do NOWEGO, RĘCZNEGO pliku `data/traction_supports.txt` (nagłówek z opisem składni i przykładem – żeby każdy mógł dopisać własny słup bez grzebania w generowanym pliku; można tam też dopisywać `part`). `gen_cantilevers.py` już ich nie pisze i tego pliku NIE rusza. Exe (`cantilevers()` w catenary_scene.cpp) czyta oba pliki do jednego katalogu; brak supports → ErrorLog. Testy (test_cantilever.cpp, klucz_uwag.cpp) też czytają oba. Wyniki solvera i td_wys25 bez zmian. NA G: ZAWSZE OBA PLIKI w `data\` (CRLF). Słupy/mocowania zmieniać TYLKO w traction_supports.txt.
- 2026-10-21 01:10: Jan: 7020-25 całość 666 mm (jak 7100-25), 7010-25 całość 719 mm. `clearance` = (całość − end) + 31 mm (pół 4050) − clamp_margin 30 mm + 4 mm luzu: 7100-25 i 7020-25 0,035, 7010-25 0,084. UWAGA: w składankach `clearance` czyta tylko `strut_insulator` – dla 7020-25 (odciąg/lina) i 7010-25 (wysięg) to na razie zapis wymiaru, nic nie pilnuje uchwytów na ich rurach; dopisać do reguł, gdy coś się na nich wbije.
- 2026-10-21 01:00: NOWE pole części `clearance` (izolator: odstęp za `length`, którego nie może zająć uchwyt na rurze). 7100-25: izolator kończy się na 666 mm (punkt end 636), 4050 ma 31 mm od osi → `clearance 0.035` (+4 mm luzu, Jan). Wszystkie `strut_insulator.length+rules.clamp_margin` w składankach → `strut_insulator.length+strut_insulator.clearance+rules.clamp_margin` (3 kV bez zmian, clearance 0). Przyczyna: 1112-1 na 1665 w td_wys25 – exe obniżało zaczep ukośnika tylko o 0,1 m (oś 4050 3,6 cm za end, wbijał się); teraz 0,2 m (15,7 cm). Zmiana nagłówka catenary_cantilever.h. gen_cantilevers.py zsynchronizowany z danymi (słupy 1665–1667, roll izolatora liny tylko w rope_arms_mount) – generator znów daje dokładnie data/traction_cantilevers.txt (porównywać bez CR).
- 2026-10-21 00:45: SCENERIA `td_wys25` (Jan): na bazie td_wys z G: (tam sieć już z `type`), słupy 1701 → 1665 (fundament 1492 sam), każdy wysięgnik z `insulators 25` (1112/1114/1122/1124 wyk. 1), przęsła `type 2C120-2C-4`, stan drutów 0 (nowe, jak td_cu_czysta; było 1). Dwa przęsła kotwiące bez typu (vis bez `type`, wieszaki 0,0) zostawione. Test sceny (atrapa, tests/catenary/data): 69/69 wysięgników złożonych, 1656 części, ZERO uwag – exe sam dobrało rury do izolatorów 25 kV, override niepotrzebny. `td_wys25.scm` w repo (tests/catenary), `td_wys25.scn` tylko na G: (plik scenerii Jana). Na G: (00:45) traction_cantilevers.txt md5 ba18055a19e7a7d7b10aa808e5e1327e (CRLF, = repo z 1665–1667 i poprawką rope_arms), td_wys25.scn f4ae90dc41466b494083207d12fc1624, td_wys25.scm 28005aca231f11af6df26a2a327d385e.
- 2026-10-21 00:35: POPRAWKA DANYCH (commit 37cfb17) – w składance `rope_arms` (105x, 125x, 127x wyk. 2–4, lina z uchwytu na ukośniku, bez izolatora) siedziały omyłkowo `roll rope_insulator -` i `roll rope -` z 18.10 22:20, przez co 40 kart nie składało się na żadnym słupie (uwaga: roll of rope_insulator, which isn't placed yet). Usunięte – stan sprzed 22:20. Teraz nie składają się tylko 1012–1015 wyk. 1 na 1666/1667/1701 (za niskie słupy); na 1665 składa się wszystko.
- 2026-10-21 00:30: SŁUPY DWUTEOWE 1665/1666/1667 (dwuteownik 200x200, wierzch 8,2/7,8/7,4 m nad główką, zero słupa w główce szyny, długość = wysokość, mount_max = wierzch − 0,15 m – miejsce na wysięgnik LPN-u/przewodu wzmacniającego; mocowania wyk. 7: 4610-07/4620-07/4630-07). NOWE słowo `foundation <model>` we wpisie `pole`: fundament stawiany automatycznie pod słupem w tym samym zerze (rola `foundation`); 1665–1667 → `siec_trakcyjna/slupy/1492-01` (fundament palowy, Jan). Zmiana nagłówka catenary_cantilever.h (pole `foundation` w `cantilever_pole`) – pełniejsza przebudowa. Solver na środku pasm (drut 5,6): 1665 983 bez uwag / 13 z uwagami, 1666 943/49, 1667 345/647 (jak 1701 – za niski na wiele kart), nie składa 40–44 jak na 1701.
**Skrót na nowy czat (18.10 wieczór):** wszystkie karty teowników (01xx, 09xx) są w danych – 356 schematów, klucz bez uwag. Ostatnie G: traction_cantilevers.txt md5 4634ee26c65d89e9ec5eaa831626df78 (22:20: izolator liny z mocowania na słupie i lina obrócone o 90° w 0177/0179 wyk. 1 i 0169 – `roll`, para 0179 przez `tee_bar_rope_pair`; 22:15: 4110 w parach ruchomych 6206-1111/-1212, 6203-1111 stoją prosto, obraca się tylko ramię – Jan; 22:10: podstawa 4170-01 dodana do 0158/0159/0172/0173 – wszystkie składanki z siodłem stawiają opcjonalne `messenger_base`), td_katalog.scm f22e4bf48d53872a10c6fda7c5b89e4e. Exe zbudowany przez Jana z 93cc9b3 (19:29) – kod od tamtej pory bez zmian (tylko dane); Jan musi go przekopiować z `build\bin\Release` do G:\Maszyna2510 (w G: był stary z 18:35). Czeka na obejrzenie przez Jana w symulatorze: 09xx, 0177/0179/0197, 0180, dwie sieci 018x/019x, łuki 0137–0174, 0167/0169. Założenia do potwierdzenia: niżej w punktach 19:00–22:00 (hk, odstępy sieci 0,30 i przewodów 0,08 w przerwach izolacyjnych, drugi przewód na łuku nietrzymany). Jan (19:51): podglądów PNG nie generować bez prośby (zjadają kontekst). Narzędzia poza repo (scratchpad, nie przetrwają): dump wyniku solvera + render PNG z t3d (matplotlib) – łatwo odtworzyć z `etap0/klucz_uwag.cpp` i `solve_cantilever_on_pole`.
- 23:55 (Jan 21:49): podwiąz łapek 6207 – linki z 4210 na łuku ramienia do hole_1 na końcu ukośnika/pręta (nie do liny nośnej): `armcords … strut.hole_1 0` w `tee_rope*`, `tee_tbar` (0138/0158/0172, 0139/0159/0173); przy pojedynczym ramieniu armcords z rozsunięciem 0 stawia DWIE nakładające się linki (do poprawy w C++, gdy będzie przebudowa). 0159/0173 wyk. 2: dwa rozstawione 6207-3 (zestaw `6207-0303`, ±0,13 m / ±5° – ZAŁOŻENIE) na linie z własnego 7120 na mocowaniu steady 0,10 (`tee_rope_mount`), zamiast z węzła ukośnika. G: traction_cantilevers.txt md5 f1b2c98a494ee6e7c1f2dde5b18804bb (td_katalog 5bc426bd… bez zmian).
- 22:25: 0180 wyk. 1 WYRZUCONE (Jan) – izolator 6113 na 4630 wbijał się w mocowanie ukośnika przy hk 1,30 i dostawał obrót 90° jak rura 6111; czym wyk. 1 jest mocowane do słupa – nie wiadomo, do wyjaśnienia. 355 teowników. NAJNOWSZE G: traction_cantilevers.txt md5 1fc10e83a8a49b083ccdc219bd75f43f, td_katalog.scm 5bc426bd59eeb75223672a8cc0197477 (md5 wyżej w skrócie są starsze).

**Teowniki 18.10 wieczór (nowy czat):** w danych doszły (generator: funkcja `tee_scheme`, tablice TEE04/TEE05/TEE06):
- 0141–0144 (sieci 3,4: 6204-02 na 4250-04 / 6205-02 na 4260-02) i 0161–0164 (sieć 5, hk 1,30: 6202-01 na 4250-03 / 6203-01 na 4260-01), nieprzechylne wyk. 1–5 jak 012x; wysięgi z tabel s. 86–89, 99–102.
- Sekcyjne przerwy izolacyjne 0115/0116, 0135/0136, 0155/0156 (wyk. 1–4; wyk. 1 = 6102 + 4330-01 + wysięg na własnym 7110): składanki `tee_swing_wire_out/_in`, `tee_bar_steady_wire_out/_in` – 4120-03 drugiego przewodu na wysięgu 0,08 m od przewodu ramion (do słupa – dalej od słupa, od słupa – bliżej; z rysunków 0115/0116), linka z `hole_1` (koniec ramienia/pręta) ukośnie do obejmy 4210 przy końcu wysięgu; `second_wire.y/.z` w wyniku. 0115/0116 ramiona 6201-3 + 6201-4 = model 6201-04 (rejestracja 113x-1/114x-1). 4130-1 (0115/0116) i 4110-1 traktowane jako uchwyty przewodu w zestawach ramion – ZAŁOŻENIE.
- Przęsła naprężenia 0120 (dwa 4120-03 ±0,04 m wokół A) i 0160 (jeden 4120-03, hk 1,30): `tee_tension` / `tee_bar_tension` – bez ramion, 4170-01 + 4170-02 w miejscu siodła, linka pionowo z `hole_1`, rejestracja `120x`; węzeł 4350 nie schodzi poniżej początku skośnego ramienia (`atleast`), przewody liczone od rury (`wire_c`, `wire_a/b` w wyniku). 0120 wyk. 2 wychodzi wtedy przewód 7 cm nad nominałem (wysięg nie zejdzie niżej na 6101-2), reszta w nominale. Wyk. 1: `mount steady` 0,0519 (wysięg poziomo na wysokości 4120).
- Klucz: 135 teowników, wszystkie bez uwag. td_katalog: rzędy teowników 10x −338, 11x −346, 12x −354, 13x −362, 14x −370 (NOWY, słup +0,10), 15x −378 (PRZESUNIĘTY z −370), 16x −386 (nowy). G: traction_cantilevers.txt md5 8567995ab1a52c841788c0539c3f681e, td_katalog.scm 9f17f71f5a8744b9ba6d21070ab99656 (19:00). Bez zmian w C++.
- 09xx (19:40, s. 257–298) w danych – 84 schematy, klucz bez uwag:
  - niskie hk 0,25–0,45 (0931–0934, 0961–0964; `tee_low`): 6107 poziomo na 7110 z dolnego zaczepu na wysokości liny, 4160 odwrócone (`flip`) pod półką, węzeł 4380 (4380-02 też odwrócone, zero na spodzie półki; głowica 4380-01 obrócona ku górnemu zaczepowi) 0,6 m od liny w stronę słupa (karta: max 0,6), odciąg linowy 9832-02 od 7130-02 na górnym zaczepie (1,00 m nad dolnym; karta: min 0,9), ramiona na 4290-04 wprost na teowniku. hk przyjęte 0,35 (6204/6202) / 0,375 (6205/6203) – tak, żeby głowica 4290 trafiła w otwór. ZAŁOŻENIA: 4380 0,6 m od liny, górny zaczep +1,00 m, odwrócenie 4380-02.
  - średnie hk 0,45–1,30 (0935–0938, 0965–0968; `tee_low_steady`, `_out`), hk przyjęte 0,90: + wysięg 6111 na własnym 7110 (mocowanie 4630) na wysokości rejestracji, ramiona na 4250/4260; do słupa linka V od liny (zaczepy ±0,10 m) do 4210, od słupa z 4230 na końcu 6107 (hole_1). 0940 (`tee_low_tension`): bez ramion, dwa 4120-03 ±0,04 m, linka V.
  - 0941–0944, 0981–0984 (hk 1,70–2,10, przyjęte 1,70 – przy 1,90 węzeł 4350 schodzi poniżej skośnego ramienia): jak 011x, ramiona na 4290-02 na wysięgu (4290-1 = 4290-02 + 4290-21, 4290-2 = 4290-02 + 4290-22), rejestracje `094x-a…d` (rura 0,2918 / 0,2243 – głowica w hole_1 / hole_2). 0944, 0984 nieprzechylne.
  - 0945–0948, 0985–0988 (hk ≥ 2,10, przyjęte 2,20; `tee_swing_steady`, `_out`): wysięg na osobnym 7110 (4630), ramiona na 4250/4260, linka z hole_2 (do słupa) / hole_1 (od słupa). 0948, 0988 nieprzechylne.
  - 097x (sieć 5, hk 1,70): 0971–0974 jak 015x, 0975–0978 jak 016x, 0970 jak 0160.
  - Mapa: 4290-3 (teownik, jedna łapka) = 4290-04 + 4290-21, 4290-4 = 4290-04 + 4290-22.
- C++ (19:40): część może mieć `model <plik>` (inny plik modelu niż numer) i `girth <skala>` (skala w poprzek przy `stretch`) – `9832-02` = model 4490-00 × 2,5, `9814-03` = 4490-00 × 1,9. Zmiana w `catenary_cantilever.h` (pola `model`, `girth`) – przebudowa catenary_cantilever.cpp i catenary_scene.cpp. Testy z build.sh przechodzą. Klucz: 287 teowników bez uwag.
- td_katalog: nowe rzędy teowników 93x (słup +0,30), 94x (+0,60), 96x (+0,30), 97x (+0,10), 98x (+0,60) – położenia niżej.
- Rozjazdowe 0178 (sieć 5, od słupa, nieprzechylne wyk. 1–5, 6206-01 na 4260-01, rejestracja 126x; hk 1,30 – ZAŁOŻENIE) i 0196 (wyk. 4, przechylne, 6206-02 na 4260-02, 6111-3, hk 1,70 z karty, nowa rejestracja `0196` rura 0,328) w danych, bez uwag. Rzędy 17x −394, 19x −402 (słup +0,10); rzędy 09xx przesunięte: 93x −410, 94x −418, 96x −426, 97x −434, 98x −442. G (19:55): traction_cantilevers.txt md5 0d479e02955cf7a402e45d8df1e74e2d, td_katalog.scm 6d086f5063ecb5e5915ec460a780ed92. Klucz: 293 teowniki bez uwag.
- 20:20 (Jan 18:22–18:26):
  - 0115/0116 (i 0135/0136, 0155/0156): lina nośna idzie MIĘDZY przewodem ramion a drugim przewodem – drugi przewód lustrzanie względem liny (`shift second_ref wire messenger.y+messenger.y 0`). W td_katalog/kluczu lina 0,04 m od przewodu ramion (słownik MID w gen_tk.py i klucz_uwag.cpp), A do liny. Odstęp przewodów 0,08 – ZAŁOŻENIE, dopytać Jana. 0115-1: 4240 1 cm poza wysięgiem (6201-04 przy samym słupie).
  - 4380 na 6107/6113/6115: 4,5 cm w +Z przed obrotem o 180° (Jan) – węzeł w osi teownika, potem `flip`.
  - 4280 na teowniku siedzi jak na rurze (Jan). 0180 w danych (`tee_tbar`, `tee_bar_tbar`, `tee_node_tbar`): 6113 z 4280-02 i parą 6206-1111 od słupa, linka między dwoma 4230 (hole_1 ukośnika/pręta – hole_1 6113), rejestracja `0180` (rura 0,2942, clamp ujemny = od słupa). 6113/6115 dostały `length` (= hole_1).
  - 0177, 0179, 0197 jak 105x (Jan): `tee_rope` (lina 9814-03 z punktu mount głowicy 4350-01 na wysokości ucha ramion), `tee_bar_rope` (wyk. 1: lina z własnego 7110 na mocowaniu steady 0,10), `tee_node_rope` (wyk. 5: z eye 4360); 0179 para 6203-1111, 0197 nowa para 6206-1212. hk 1,30.
  - Dwie sieci „analogicznie” (Jan): 0181, 0182, 0192, 0193 wyk. 4/5 – `tee_two_nets` / `_bar`: sieć B 0,30 m dalej od słupa (NET_GAP, ZAŁOŻENIE z rysunku 0181), lina B hk 1,30 w 4160 na poprzeczce 6124 (głowica 4370-2 na 4350-02; wyk. 5 4370-5 + 4370-4) na skośnym ramieniu, koniec poprzeczki na linie 9814-3 do hole_1 ramienia/pręta, wysięg 6111-8 na drugiej głowicy 4370, ramiona A do słupa i B od słupa (hangarms przy `point wire wire_b`), linka 9812 z hole_2 poprzeczki do 4210 na końcu wysięgu; `wire_b`, `messenger_b` w wyniku. Wyk. 5: obejma poprzeczki wychodzi minimalnie za koniec zakresu na 6103 (uwaga solvera).
  - C++: `girth` też w `vee`, `armcords`/`armropes`.
  - td_katalog: rzędy teowników 10x −338 … 19x −410 co 8 m (17x −394, 18x −402 nowy, 19x −410), 09xx 93x −418, 94x −426, 96x −434, 97x −442, 98x −450. G (20:20): traction_cantilevers.txt md5 83959ec1375eee6d2eb183f8477b433a, td_katalog.scm 0928a88ba2b21840153eb81a59d26051. Klucz: 317 teowników, uwagi: 0115-1 i 018x/0192/0193 wyk. 5 (obejma 4370-5).
- 20:55 (Jan 18:54): 0115/0116 to prosta – w tabelach ramiona łukowe 6201-3/-4 to błąd katalogu (wyk. 1 0115 z 6201-04 wbijał 4240 w izolator); przyjęte 6201-02 (rejestracje 111x-1 / 112x-1). 6111 na głowicy 4370 obrócone o 90° (`roll steady -` w `tee_two_nets`, `_bar`); teowe 6115 bez obrotu (`tee_two_nets_tee`, `_bar_tee`). 0184 w danych: 6115-01/-02, sieć A para ruchomych 6206-1111 (z 4110) na 4280-02, sieć B sztywne 6206-01 na 4280-01 (przydział 4280-1/-2 – ZAŁOŻENIE), rejestracja `0184` rura 0,2942. G: traction_cantilevers.txt md5 6f0c6b267089802ae9796d60375128f3, td_katalog.scm 24ee6e49fac7ce59770d8bec498f3203. Klucz: 319 teowników, uwagi tylko 018x/0192/0193/0184 wyk. 5 (obejma 4370-5 ok. 8 cm za slide_max 6103).
- 21:10: 0194 w danych NA PRÓBĘ (Jan: bliżej słupa 6205-02, dalej para ruchomych 6206-11 = 6206-1111, oba na 4280-2 na 6115; rura pod 6206 → 6205-02 wisi 5,7 cm za nisko – czeka na decyzję Jana). 4370-02/-04 przeeksportowane przez Jana: `eye` Z +0,006 (było −0,006). Obejma 4370-5 poprzeczki w wyk. 5 dwóch sieci na 3,591 m od zera 6103 (slide_max 3,505) – Jan: wypada w zakresie występu „eye”, może przesunąć slide_max (nic innego nie siedzi dalej niż 2,49 m). Podglądy PNG 0181-5 i 0194-4 renderowane skryptem poza repo (t3d LOD0 + dump wyniku solvera, matplotlib). G: traction_cantilevers.txt md5 edd33355f112d65e1db1e842980c3ee6, td_katalog.scm b654dac18b50fd7f325a10ad7d676b7d.
- 21:15 (Jan 19:10, cały rząd dwóch sieci): łapki sieci B nie trafiały w mocowanie – `hangarms` liczył punkt zawieszenia od zera układu, a nie od bieżącego punktu `wire` (przestawionego na przewód sieci B), więc wspornik B stał 0,30 m za blisko. Poprawka w `catenary_cantilever.cpp` (punkt zawieszenia = `wire` + holder); dane bez zmian; przebudowa exe: tylko catenary_cantilever.cpp. Sprawdzone na podglądzie 0192-4 i 0194-4.
- 21:20 (Jan 19:13): w wyk. 5 dwóch sieci obejma 4370-5 poprzeczki wypadała na występie 6103 pod linkę – pominięta, zawias 4370-4 wpięty wprost w `eye` 6103 (`point xbar_pivot strut.eye`); lina sieci B leży wtedy na poprzeczce na hk ok. 1,354 (zamiast 1,30), wynik `messenger_b_at`. Wysięg wyk. 5 nadal na 4370-5 + 4370-4. G: traction_cantilevers.txt md5 d1720d48d95c85e89bd7c61b75111452 (td_katalog bez zmian, b654dac1…). Klucz: uwagi tylko 0194 (6205-02 5,7 cm).
- 21:25 (Jan 19:15): 0194 – wysięg 6115 pochylony (ok. 1,4°, w górę w stronę toru), żeby przechodził przez oś rury nad obydwoma punktami zawieszenia (6205-02 ucho 0,022, 6206-11 0,079, sztywne 4280-2): składanki `tee_two_nets_tee_tilt` / `tee_two_nets_bar_tee_tilt` (prosta `tilt` przez oba punkty, węzeł na skośnym ramieniu dobierany w `repeat`). Wsporniki ramion przechylają się razem z rurą (Jan 19:18; `hangarms`: oś wspornika wzdłuż rury, wspornik ze stałym uchem przesuwany wzdłuż rury tak, żeby ucho trafiło w punkt zawieszenia; przy rurze poziomej bez zmian – klucz i td_katalog identyczne). Wymaga przebudowy catenary_cantilever.cpp. Klucz: 321 teowników, bez uwag. G: traction_cantilevers.txt md5 bc38b1c7cf1216d3987c15fe289c75fc.
- 21:40 – WSZYSTKIE KARTY TEOWNIKÓW W DANYCH (356 schematów, klucz bez uwag):
  - przęsła naprężenia na łuku: 0137 (przechylne do słupa, 6205-02 na 4260-02 na 6111), 0138/0140/0158/0172/0174 (nieprzechylne od słupa, 6113 na węźle 4350, na końcu 4290-04 + głowica -22/-21, ramiona 6207-12 / 6205-02 / 6207-03 / 6203-01, linka między 4230 – składanka `tee_tbar` jak 0180; rejestracje `0138` rura 0,1964 i `0140` 0,2243, 4290 hole_2), 0139/0159/0173 (ramiona 6207 na linie 9814-3 jak 0177, `tee_rope`; węzeł 4350 najniżej na początku skośnego ramienia – lina lekko w dół do ucha). 0158/0159/0172/0173 z 4170. hk: sieci 1–4 1,70, sieć 5 1,30, 0159 1,70 (rysunek). DRUGI PRZEWÓD (wyprowadzany do kotwy, 0,15 m wyżej na rysunkach) – w tabelach brak 4120, więc wysięgnik go nie trzyma; do przęsła/edytora. ZAŁOŻENIE do sprawdzenia przez Jana.
  - 0167 (`aux_steady`) i 0169 (`aux_rope`): bez teownika, tylko zaczep 4630 na wysokości przewodu (mount steady 0,22 / 0,10); 0167 wysięg 6111 na 7110, 6203-01 na 4260-01, linka pionowo do liny nośnej; 0169 lina 9814-3 z 7120 do ucha 6207-03, linki z łuku ramion do liny. Karty to komplety 2× (wysięgniki rozstawione wzdłuż toru) – tu jeden; drugi stawia sceneria/edytor.
  - C++: przy schemacie bez ról strut i stay `solve_cantilever_on_pole` nie stawia mocowań ukośnika/odciągu (0167, 0169). Przebudowa: catenary_cantilever.cpp.
  - G: traction_cantilevers.txt md5 d3f80c88fba085af4195a7961b9e4dae, td_katalog.scm f22e4bf48d53872a10c6fda7c5b89e4e.
- 21:50 (Jan 19:31, zrzut 0138 z symulatora): wspornik 4290-04 / 4280 nie siedział na teowniku – solver brał domyślny promień rury 0,019. Teraz `radius` w części = odległość zera od spodu profilu: 6113 0,045 (półka na dole), 6115 0,0 (spód w zerze), 6107 0,045. 6113 w 0138/0158/0172 (ramiona 6207 z łukiem do 0,464 nad drutem) podniesiony nad łuk: rejestracja `0138` rura 0,5824 (4290 hole_6, spód 6113 0,537); `0140` 0,2503 (hole_2), `0180` 0,3202, `0184` 0,2752. G: traction_cantilevers.txt md5 2db5b79b76d15b58b9521647dac5bd82 (td_katalog bez zmian). Tylko dane.
- 21:55 (Jan 19:40): na teowym wysięgu 6115 (0184, 0194) nie ma obejmy 4210 (opaska na rurę 6111) – linka 9812 z hole_2 poprzeczki do drugiego 4230 (`cord_holder_b`) w hole_1 na końcu 6115. Rozjazd łapek w 019x w symulatorze był od starego exe w G:\Maszyna2510 (18:35, sprzed poprawki wspornika) – Jan nie przekopiował nowego z build\bin\Release. G: traction_cantilevers.txt md5 8bdb7cea1be8d4b4d087be961641eae4.
- 22:00 (Jan 19:44): wyk. 5 dwóch sieci – wpięcie 4370-4 wprost w eye 6103 wbijało się w dwuceownik; przywrócona obejma 4370-5 poprzeczki, stawiana na samym `slide_max` 6103 (leg.end), lina sieci B schodzi do hk ok. 1,267 (wynik `messenger_b_at`; w scenerii testowej lina B dalej podawana na 1,30 – dla edytora brać z wyniku). G: traction_cantilevers.txt md5 9118c867bafb125dfcae4fcd93d130fa.
- Dalej (poza teownikami): kotwy, inne słupy niż 1701, dobór karty z odległości, edytor, LPN-y i linie wzmacniające (niżej).
- ODŁOŻONE (2026-10-21): **LPN-y i linie wzmacniające** – wysięgniki na słupach/bramkach, po których idzie jedna lina (wzmacniająca) albo 3 przewody (LPN). Użytkownik nie ma teraz pod ręką dokumentacji – wrócić, gdy ją znajdzie. Szkic koncepcji (nic nie zrobione): (1) wysięgniki jako zwykłe `scheme` w traction_cantilevers.txt z nową rolą, mocowania z traction_supports.txt (pewnie te same lub podobne co wysięgników sieci), miejsce nad `mount_max` (zapas 0,15 m), nazwane punkty zawieszenia `cable_1..3`; (2) kable jako osobna instytucja, NIE TTraction: wpis w pliku catenary, np. `node … cable type <typ> from <wysięgnik|x y z> to <wysięgnik|x y z> endcable`, rysowany po punktach początku i końca ze zwisem (catenary_solver), z daleka linie, z bliska walce jak druty sieci – docelowo też zamiennik node lines (telefon, nn); (3) typy w nowym `data/traction_cables.txt` (liczba przewodów i ich rozstaw, średnica, materiał, zwis/naciąg, izolatory). Pytania do użytkownika: karty katalogowe wysięgników LPN/wzmacniających i modele; typy przewodów; izolatory (wiszące/stojące); strona słupa i miejsce na bramkach; czy zacząć od samych kabli punkt–punkt.

## Stan poprzedni – 2026-10-18 16:45

**Zasady pracy (Jan 18.10):** notatki commitować RAZEM ze zmianami kodu/danych – jeden krok = jeden commit (było >100 commitów). Pliki na G: zawsze z NOWEGO folderu w outputs + sprawdzenie md5 po zapisie.

**Teowniki – co jest (stary katalog Kolprojekt, `kolprojekt1.pdf`; przegląd kart i mapa stron: KONCEPCJA.md pkt 8):**
- W danych 63 schematy teownikowe, wszystkie składają się na 1701 bez uwag (td_katalog rzędy „teowniki 10x/11x/12x/13x/15x” x = −338…−370, słupy +0,10 m – mocowanie 4620 na wysokości liny jest 1–2 cm nad mount_max 1701): 0108, 0109 (wyk. 1–5), 0111–0114 (wyk. 2–4), 0121–0124 (wyk. 1–5; 0123 bez wyk. 1), 0131–0134 i 0151–0154 (wyk. 2–4; sieć 5 hk 1,30).
- Klocki C++ (catenary_cantilever.cpp): `tee` (bryła 7110+6101 na zawiasie, pręt 4310 albo 4320 z hole_1…3 poziomo, siodło na poziomym ramieniu 6101; człon `leg` = slide_min..max skosu), `tee_bar` (siodło na pręcie 4330, ukośnik 6102/6103 punktem `hole_1` w `eye` pręta; eksport punktów `strut.*`, `stay.*`, człon `leg` gdy ukośnik ma slide_min/max). Parser: schemat może nie mieć registration.
- Składanki (gen_cantilevers.py): tee_swing/_out (011x, 013x, 015x, 012x wyk. 2–4), tee_messenger (0108, 0109 wyk. 2–4), tee_bar_messenger (0109 wyk. 1, 5), tee_bar_steady/_out (012x wyk. 1: wysięg na własnym 7110 z 4630), tee_bar_node/_out (012x wyk. 5: węzeł 4360 na 6103). Tablice TEE6101, TEE01, TEE02, TEE03 w generatorze.
- Linka 9812 (4490-00) z uchwytu 4230 (wisi swobodnie, sworzeń z zawleczką): do słupa z `hole_2` 6101 / `hole_2` 6102 / `eye` 6103 (potwierdzone), od słupa z `hole_1` (koniec ramienia 6101 albo pręta 4330). Obejma 4210 może być cofnięta (Jan).
- Klucz uwag liczy `etap0/klucz_uwag.cpp` (g++ z world/catenary_cantilever.cpp, argument: katalog data; wynik do `gen_tk.py <plik>`); RAISE w gen_tk i w klucz_uwag.cpp muszą być zgodne.
- Pliki na G: 2026-10-18 16:45: traction_cantilevers.txt md5 0194bbc268e4b26f40c2bd1887f3af64, td_katalog.scm 9f04ea7b707ebd665c6eb5264aa5ef40. Jan obejrzał 0111 („bajka”); reszty jeszcze nie.

**Ustalenia 16:40–17:35 (Jan):**
- Wszystkie linki z 4490-00 (średnica modelu 4 mm). 9814-3 (KB35, ~7,5 mm) i 9832-2 (stal 6×24×7 Ro-Zn, ~10 mm) – przeskalować w poprzek (~1,9 / ~2,5) w X i Y modelu; pogrubione pętle na końcach – martwić się dopiero, gdy będzie widać.
- 5420 pomijany: linka 4490 wprost na linę nośną (0167).
- 7130: `7130-01` sam izolator (eye 0,1778), `7130-02` z dwoma uszami 6509 (nasze wykonanie, w 09xx zawsze 1× 7130 + 2× 6509; eye 0,3183 = zaczep liny 9832-2). Łańcuch odciągu 6305/5290 pomijany, lina od `eye` 7130-02 do `eye` 4380-01.
- 6107: jedna para `slide_horizontal_min/max` na całą długość (nie dzielić na strefy – granice wyjdą z geometrii), na SPODZIE półki (Z −0,045), bo 6107 ma półkę na dole; siodło 4160 obrócone o 180° wokół osi teownika (klocek `flip`), lina 10,6 mm pod półką; czy inne części też siedzą odwrotnie – sprawdzić na pierwszym teście 09xx w symulatorze.
- Nowe modele (sprawdzone 17:35, punkty w danych jako `part` bez schematów): 6107-01…06 (hole_1 1,385…3,635 co 0,45; slide 0,085…hole_1−0,05 na Z −0,045), 6113-01…04 (hole_1 2,945/3,445/3,845/4,245; slide jak 6107), 6115 pliki `6115-01/-02` = katalogowe 6115-3/-4 (hole_1 3,850/4,250 Z +0,0446; slide Z 0 od 0,13), 6124-01/-02 (hole_1/hole_2 na 1,05/1,25 m, Z −0,025/−0,0548; slide Z 0 od 0,13), 7130-01/-02, 4170-01/-02. 4370 (17:45): `4370-02` = głowica (zero = oś obrotu, `eye` (−0,0883; −0,006) sworzeń) na obejmie 4350-02 (jak 4350-01); `4370-05` = obejma na belkę, `eye` 78,5 mm pod zerem = oś zawiasu; `4370-04` = zawias (zero w `eye` 4370-05, `eye` jak w 4370-02). Komplet modeli do teowników jest.

**Teowniki – dalej (kolejność):**
1. Przerwy izolacyjne 0115/0116, 0135/0136, 0155/0156 (drugi przewód na 4120-3 na wysięgu, jak `_second_wire` w rurowych) – części są.
2. Nieprzechylne sieci 3–4 i 5: 0141–0144, 0161–0164 (jak 012x; ramiona 6204/6205/6202/6203) – części są; tabele s. 86–89, 99–102.
3. Przęsła naprężenia 0120, 0160, 0170 (4170: podstawa 4170-01 na górze półki = oś obrotu, głowica obrotowa 4170-02 z `rope` 50,7 mm nad półką i zamierzonym mimośrodem Y −2,7 mm; na razie wzdłuż toru, obrót w kierunek liny – edytor), dwa 4120-3, bez ramion.
5. 09xx (s. 257–298), rozjazdowe 0177–0197, łuki przęseł naprężenia 0137–0140/0158/0159/0172–0174, 0167, 0169.
- 4340-01 nie występuje w żadnej tabeli (Jan nie wie, do czego) – pominięty.

**Teowniki – stan 2026-10-18 00:20 (koniec sesji)**
- Przegląd kart: KONCEPCJA.md pkt 8 (wszystkie karty 01xx i 09xx, części z tabel, mapa stron).
- Ukośnik 6101 (BN-71/9317-97, rysunek od Jana): wielkość 1/2/3 = 6101-2/-3/-4, l 2060/2380/2730, a 1350/1780/2210, ramię poziome 650 do otworu ø11 (20 mm od końca, 45 mm pod górą półki), profil T80×80×9. „45°” na rysunku to NIE kąt ramienia: kąt wynika z l i a – 49,0° / 41,6° / 35,9° (Jan tak modeluje). Wznios stały ~1,56–1,60 m. Izolator 7110 leży w osi ramienia, solver liczy kąt z położeń (nominalnie jak wyżej ± przechył).
- Wyeksportowane (G:\Maszyna2510\models\siec_trakcyjna\components, sprawdzone 00:10–00:20): 4310-02/03/04 (`eye` 1,27/1,72/2,17 w −Y), 4320-02/03/04 (`hole_1…3` co 50 mm, 40 mm pod osią: 1,21/1,16/1,11 dla -02, +0,45 na wielkość), 4330-01 (`hole_1` 1,375, `eye` 0,693 / Z −0,0625), 4330-05 (`hole_1` 4,075, `eye` 3,545 / Z 0), 4340-01 (jak 4330-01, `hole_1` 1,695 – NIE występuje w tabelach kart teownikowych, Jan nie wie skąd), 6101-02/03/04 (zero przy dolnym izolatorze, model ułożony jak w wysięgniku – ramię w +Z/−Y; `eye` przy zagięciu ~ oś pręta górnego, `hole_1` koniec ramienia 650 (siodło), `hole_2` na skosie ~100 mm od zagięcia – przeznaczenie nieznane), 6102-01 (prosty, 36,6°, `hole_1`/`hole_2` co 70 mm), 7110-01 (`eye` 0,200 w −Y), 7120-01 (`eye` 0,170). 6101-03/-04 poprawione przez Jana 00:15 (kąt zero→hole_2 41,67°/36,0° – zgodny z kartą); 6101-03 `hole_1` 0,705 od `eye` w Y, w -02/-04 0,710 – do sprawdzenia.
- Moje odczytanie (do potwierdzenia): przechylne – `eye` pręta 4310 łączy się z `eye` 6101 (pręt leży na półce przy zagięciu), siodło 4160 na `hole_1` 6101; nieprzechylne – `eye` 6101 w jednym z `hole_1…3` pręta 4320 (dobór skokowy); wyk. 1 – 6102 jednym z otworów w `eye` pręta 4330-01, siodło na `hole_1` pręta. Odstęp mocowań z modeli ~1,72 m (karta ~1,80) – różnicę bierze przechył.
- Brakuje do 0111/0112: 4160, 4230, 4350 (położenie 4350 na ukośniku – Jan: „ogarnie się”, otwory albo zakres przesuwu w 6101). Dalej: 6103, 6107, 6113, 6115, 6124, 4170, 4360, 4370, 4380, 7110-02, 7130, odciąg linowy 9832-2.
- Następny krok: po eksporcie 4160/4230/4350 – składanka przechylna 0111/0112 (`tee_swing`?): pręt górny od 7120 poziomo, ukośnik od 7110 z kątem z geometrii, siodło, wysięg 6111 na 4350, ramia jak 11xx, cięgno 4490-00 od 4230 do 4210.

**Teowniki – pierwszy wysięgnik 0111 (2026-10-18 14:40)**
- Części sprawdzone 18.10: 4350-01 (głowica obrotowa: zero w osi obrotu, `eye` rura/teownik wysięgu, `mount` lina), 4350-02 (obejma na teowniku, `eye` = oś obrotu głowicy 43,2 mm pod zerem), 4380-01/-02 (to samo na 6107; głowica ma tylko `eye` pod odciąg linowy), 4160-01 (siodło: zero na górze półki, `rope` 10,6 mm wyżej), 6101-02/03/04 z `slide_min/max` (skos, węzeł 4350) i `slide_horizontal_min/max` (góra półki, siodło; 175 mm za `eye` do 50 mm przed `hole_1`). 4350 występuje z 6111, z teownikiem 6113 i z liną 9814-3 (0177–0179, 0197); w dwóch sieciach zamiast niego 4370, w wyk. 5 – 4360, w 09xx niskich – 4380.
- Mocowania: stary katalog (kolprojekt1 s. 183, karta 33-0501) – te same 4610 (dół, izolator 7110) i 4620 (góra, na wysokości liny, izolator 7120). hk sieci 1–4 = 1,70, sieci 5 = 1,30 (karta 13-0002, s. 11).
- Geometria z modeli: przy 4610 (0,2285 m od czoła) zakres siodła pokrywa pasmo A z karty prawie co do cm (wyk. 2: A 1,77–2,23 przy karcie 1,75–2,20). Przy 4620 na 180 mm pręt poziomy wymaga lekkiego obrotu bryły: teownik opada ku torowi o 0,8° / 0,8° / 1,2° (wyk. 2/3/4), odstęp zaczepów ~1,72 m (karta ~1,80).
- Nowy klocek C++ `tee <zaczep ukośnika> <zaczep pręta> <lina>` (catenary_cantilever.cpp): bryła 7110+6101 wokół dolnego zaczepu, kąt z warunku poziomego pręta 4310 (długość 7120 + 4310 do `eye` ukośnika), wysokość dolnego zaczepu z liny w siodle (`strut.drop`), górnego z ucha (`stay_mount.shift`); człony strut_insulator, tee, stay, leg (+ położenie `end`); punkty strut_pin, strut_start, stay_pin, stay_start, strut_eye, saddle i strut.<punkt> (wszystkie punkty 6101 w układzie wysięgnika); wartości strut.tilt, messenger_clamp.slide; ostrzeżenie, gdy lina poza zakresem siodła albo obrót > 5°.
- Składanka `tee_swing` (gen_cantilevers.py): wysięg 6111 na 4350 na wysokości zestawu ramion (`level` na `leg`), głowica bez obrotu (rura pozioma), ramiona 6201-02 na 4240 jak 111x-1, linka 4490-00 pionowo od `strut.hole_2` do 4210 na wysięgu. ZAŁOŻENIE: `hole_2` ukośnika (~100 mm od zagięcia) to miejsce uchwytu linki 4230 (modelu 4230 brak; Jan nie wiedział, do czego jest hole_2). 6111-1/2/3 nie sięgają pod hole_2 o 2–8 cm – obejma 4210 staje 2 cm od końca rury, linka lekko skośna.
- Schematy `scheme 111 2/3/4` (wyk. 2–4, A 1,75–2,20 / 2,20–2,65 / 2,65–3,10, hk 1,70). W td_katalog rząd „teowniki 11x” na x = −338 (za próbą 25 kV, reszta pola bez zmian), słup podniesiony o 0,10 m (mocowanie 4620 na wysokości liny wypada 1–2 cm nad mount_max 1701). Klucz przeliczony solverem (program poza repo jak dotąd). Pliki na G: 2026-10-18 14:40: traction_cantilevers.txt md5 16ec6892ee232f412b46a12e6cc6e1f8 (14:52: eye/mount 4350-01 zamienione, uchwyt linki 4230-01 w hole_2, wisi w linii linki), td_katalog.scm 87f1011a2bce45f00296b7d8fb184332.
- Wymaga przebudowy exe: tylko `world/catenary_cantilever.cpp` (nagłówki bez zmian).
- 14:53 Jan obejrzał 0111 w symulatorze: „Bajka”. 4230 wisi swobodnie (sworzeń na zawleczkę). Linka: krótkie ramiona (do słupa) z `hole_2`, długie (od słupa) z `hole_1`; obejma 4210 może być cofnięta (normalne przy składaniu).
- 15:00: 0112–0114 w danych (TEE01 w gen_cantilevers.py): 0112 prosta od słupa (6111-6/6/7, 6201-02, 112x-1), 0113 łuk do słupa (6111-1/2/3, 6201-04, 113x-1), 0114 łuk od słupa (6111-6/7/8, 6201-04, 114x-1); od słupa składanka `tee_swing_out` (linka z `hole_1` do obejmy w miejscu z zestawu ramion). Wszystkie bez uwag w paśmie (poza skrajem −2 cm siodła na dolnej granicy pasma). td_katalog: rząd „teowniki 11x” x = −338, 12 wysięgników. G: traction_cantilevers.txt md5 8dac0b6bed079247307ed55aeea27352, td_katalog.scm f3261799ad40f554494282ef53c447ce.
- 15:55: 0108 (przechylne) i 0109 wyk. 2–4 (nieprzechylne) – samo podwieszenie liny, składanka `tee_messenger` (bez zestawu ramion – schemat może nie mieć registration; poprawka w parserze catenary_cantilever.cpp). Klocek `tee` uogólniony: pręt łączy się z uchem 6101 punktem `eye` (4310) albo jednym z `hole_1…3` (4320, 40 mm pod osią); otwór z najmniejszym obrotem bryły, BEZ preferencji środkowego (Jan: preferowany środkowy, ale nie opierać się na tym), wartość `stay.joint`. 0109: oba izolatory 7110 (7110-2 = 7110-01, Jan). Wychodzi hole_1 i obrót ±0,15–0,25°. td_katalog: rząd „teowniki 10x” (x = −338, słup +0,10 m), 11x przesunięte na x = −346. Klucz bez uwag dla wszystkich 18 teowników. G: traction_cantilevers.txt md5 7a897c7f3ea6206157975dde5d4dbd0c, td_katalog.scm 86557722e7fea651a788fe4ae80092c7. Wymaga przebudowy: catenary_cantilever.cpp.
- 0109 wyk. 1 (6102 + 4330-01) i 5 (6103 + 4330-05): Jan doda `slide_horizontal_min/max` w 4330 (siodło na pręcie, nie na ukośniku). 6102: hole_1/hole_2 prawdopodobnie pod 4230; 6103 („pojebane”, przekrój nie pasuje do obejm) łączy się prawdopodobnie z 4330-05 w `hole_1`, `eye` 4330 do czegoś innego, może tylko 4370-05 do niego pasuje. 6103-01 jest wyeksportowany (jeszcze nieobejrzany). 7110-02 = 7110-01.
- 16:00: 0109 wyk. 1 i 5 w danych – nowy klocek C++ `tee_bar <zaczep ukośnika> <zaczep pręta> <lina> <punkt ukośnika>` i składanka `tee_bar_messenger`: siodło na pręcie 4330 (`slide_horizontal_min/max` w 4330-01/-05, Jan 15:55), pręt poziomy na wysokości liny, ukośnik obracany tak, żeby jego punkt trafił w `eye` pręta. Z geometrii (nie z założenia Jana): 6102 `hole_1` → `eye` 4330-01; 6103 `hole_1` → `eye` 4330-05 (7110 + 6103 do hole_1 = 4,325 m przy ~2,25 m odstępu; do hole_1 pręta odstęp wyszedłby 0,65 m). 6103 leży w modelu poziomo (obrót −32° to jego nachylenie). Wynik na 1701: wyk. 1 odstęp zaczepów 0,83 m (karta ~0,75), zakres siodła daje A ~1,20–1,70 (karta 1,30–1,75, na górnej granicy 5 cm za zakresem); wyk. 5 odstęp 2,35 m (karta ~2,25), A ~3,94–4,40 (karta 3,70–4,50). Literówki w modelach (do poprawy przez Jana): 4330-05 ma drugi pusty `eye` w miejscu hole_1, 4340-01 ma dwa `slide_horizontal_min` (brak max). G: traction_cantilevers.txt md5 14e1ffe3adca54c624441a4e43869dc3, td_katalog.scm fa00972a4bb27cb3ef4b24e15aac9f2b.
- 16:30: 0121–0124 wyk. 1–4 w danych (TEE02 w gen_cantilevers.py; tabele s. 71–74 przeczytane): wyk. 2–4 = tee_swing/tee_swing_out z prętem 4320 na 7110; wyk. 1 = nowe składanki `tee_bar_steady` / `tee_bar_steady_out` (tee_bar + wysięg 6111 na własnym izolatorze 7110 z mocowania 4630, `mount steady 0.22`; linka z 4230 w `strut.hole_2` 6102 do słupa / w `stay.hole_1` pręta od słupa). `tee_bar` eksportuje teraz też punkty pręta `stay.<punkt>`. Wysięgi z tabel: 0121 1/1/2/3, 0122 5/6/6/7, 0123 (bez wyk. 1) –/1/2/3, 0124 6/6/7/8; ramiona 6201-02 (0121/0122), 6201-04 (0123/0124). Pasma A 3/4 na karcie 0121 wyglądają na 2,20–2,75/2,75–3,10 – przyjęte standardowe 2,20–2,65/2,65–3,10. Wyk. 5 czeka na 4360-01 i 6103 ze slide_min/max (Jan: 4360 przesuwa się po 6103). td_katalog: rząd „teowniki 12x” x = −354, słup +0,10; klucz bez uwag. 4170-01 (podstawa, zero na górze półki = oś obrotu) i 4170-02 (głowica obrotowa, `rope` 50,7 mm nad półką, Y −2,7 mm – zamierzony mimośród) są – do przęseł naprężenia (na razie głowica wzdłuż toru, obrót w kierunek liny zrobi edytor). G: traction_cantilevers.txt c3c92f2c77a6ae5aa75c71a65c225a0c, td_katalog.scm 84ca998d74d8ff56a54b57922a32c7ec.
- 16:35: 0121–0124 wyk. 5 – składanki `tee_bar_node` / `_out`: tee_bar (6103 + 4330-05) + węzeł 4360-01 (JEDNA część, bez głowicy; zero w osi 6103, `eye` (0,0425; −0,0759) = sworzeń wysięgu) przesuwany po 6103 (`slide_min/max` 0,245–3,505 m w osi 6103; tee_bar robi z nich człon `leg`), wysięg 6111-4/-8 poziomo od `eye`. Uchwyt linki 4230 do słupa w `eye` 6103 (0,5 m od hole_1, 50 mm pod osią) – POTWIERDZONE (Jan 16:35); od słupa w `hole_1` pręta. Zakres siodła wyk. 5 daje A ~3,94–4,40 (karta 3,70–4,50). G: traction_cantilevers.txt 894fec8b450aa042bdf963ad621185d4, td_katalog.scm f4a7d0d23f22fc2da963f077e3497763.
- 16:33 (Jan): z belek 4320-02/03/04, 4330-01/05, 4340-01, 6102-01, 6103-01 usunięte fazy LOD (zostało samo `_LOD0`; przejścia faz było widać z daleka) – punkty bez zmian; exe daje samotnemu `_LOD0` zakres 0–500 m. W 6101 i 4310 LOD-y zostają (Jan: OK).
- Dalej: 0112–0114 obejrzeć (od słupa: linka ukośna od końca pręta / 6101), nieprzechylne 0121–0124 (4320 z `hole_1…3`, wyk. 1: 6102 + 4330-01, wyk. 5: 6103 + 4330-05), 4340-01 (nie ma w tabelach), 09xx.

**Stan w skrócie (21:55)**
- WSZYSTKIE karty tomu 3 są w danych: 10xx (100x–109x, 1099), 11xx (z 117x/118x), 12xx (120x–129x, 1267–1269, 1287–1289), z ramionami rozjazdowymi 6206/6207/6208/6209/6212/6203-11 – szczegóły w punktach 3a–3d niżej. Wszystkie schematy (681) w `td_katalog` na 1701.
- Parasole: działa wspólne mocowanie tej samej roli (4640/4650/4660) i od dziś 4670 (ukośnik jednej strony 4610-NN ze śrubami + odciąg drugiej 4650-NN z nakrętkami; Jan poprawił: NIE 4660). Wspólna wysokość = średnia, ale nie ponad `mount_max` słupa. W `td_katalog` ostatni rząd (x = −314): 10 parasoli + 4 z 4670 (u11 0770-2/0790-1, u12 1002-1/0738-1, u13 1002-1/1112-1, u14 0781-3/0748-2 – ta ma też wspólne 4630/4660). Szczegóły w „Wysięgnik na słupie”.
- Izolatory 25 kV (Jan 20:56, modele `7010-25`, `7020-25`, `7100-25`; punkt `end` 0,6401 / 0,636 / 0,636 m – dwa razy 3 kV; w plikach submodele nazywają się jeszcze `7010-11_LOD*` itd.): w danych części `-25`; w scenerii słowo `insulators 25` (było parsowane, teraz działa w `catenary_scene.cpp`): każdy izolator schematu NNNN-xx podmieniany na NNNN-25, brak części → błąd w logu i stary izolator. Rury 3 kV z dłuższymi izolatorami się nie mieszczą (4400 bez pasującego otworu), więc próba z `override strut/stay`: ukośnik 2 kroki krócej (0,5 m), odciąg 1 krok (0,3 m), dobrane solverem na 1701. Zostaje ostrzeżenie „steady_clamp too close to the start of the strut” (oprócz 1116-1) – wysięg wypada przy długim izolatorze. Rząd x = −326 w `td_katalog`: 1116-1, 1114-2, 1112-1, 1212-1, każdy na 3 kV i obok na 25 kV. Prawdziwych kart 25 kV nie ma – do ustalenia z Janem, czy to ma zostać próbą.
  - 21:20 (Jan): kart wysięgników 25 kV nie ma, „lepić na oko”. Exe sam dobiera rury przy `insulators <zestaw>` (`catenary_scene.cpp`): dla ukośnika, odciągu i wysięgu, przy których jest izolator schematu, z tej samej rodziny (prefiks NNNN-, ten sam `kind`) bierze długość najbliższą pierwotnej minus przyrost izolatora oraz po jednej sąsiedniej; składa wszystkie kombinacje (najwyżej 27) i bierze tę z najmniejszą liczbą uwag solvera, przy równej – najbliższą. `override` rury w scenerii wyłącza dobór dla niej. Nowy akcesor `cantilever_catalog::parts()`. W `td_katalog` (x = −326) bez override: 1116-1, 1114-2, 1112-1, 1212-1, 1110-1, 1232-1 – na 1701 wychodzi ukośnik i odciąg o krok krócej; 1116-1 bez uwag, pozostałe z „steady_clamp too close to the start of the strut”, 1110-1 słabo (ukośnik 6001-01 już najkrótszy, 4400 bez otworu, 4240 3,7 cm od rury wysięgu).
  - 21:29 (Jan): na 1232 (i innych) 4050 wysięgu wbijał się w dłuższy izolator ukośnika (to była uwaga „steady_clamp too close to the start of the strut”). Dobór w exe dostał drugą oś: dolny zaczep ukośnika schodzi co 0,1 m (do 0,5 m), aż znikną uwagi poza ścięciem odciągu do `mount_max`; zostaje najmniejsze obniżenie (wartość `strut_mount.drop` w wynikach). Na 1701: 1112-1 i 1232-1 – 0,2 m, ukośnik 6001-03. 1110-1 nadal z uwagami (najkrótszy ukośnik).
- 21:36 (Jan): izolator wysięgu z rurą (rola `steady_insulator`, 7010) i jego rura (rola `steady`, 6111/6011) – ćwierć obrotu wokół własnej osi, jak izolator odciągu na szekli; „każdy izolator jest tak samo mocowany”. Generator dopisuje `roll steady_insulator -` i `roll steady -` na końcu każdej składanki z `place steady_insulator` (swing_steady, swing_steady_vee, top_head_contact, top_head_in, top_head_out). Peronowe (`platform`) BEZ obrotu – Jan 21:44: „tam ma być tak jak było”; 07xx po obrocie dobrze.
- 21:46 (Jan): 1110 (wysięgnik z trzema zaczepami, A 1,45–1,75) nie istnieje w wersji 25 kV – uchwyt łapek 4240 wchodzi na izolator wysięgu 7010-25; zamiast niego 1111. W rzędzie prób 25 kV `td_katalog` 1110-1 zamienione na 1111-1 (na 1701: ukośnik 6001-02, odciąg 6007-01, zaczep ukośnika 0,2 m niżej, bez uwag). 4050 wysięgu na 25 kV po obniżeniu zaczepu – Jan: OK.
- Odłożone decyzją Jana (17.10): zastrzał 4800 (wyrzucony z listy), wysuw pręta 4620-00 (zostaje 180 mm, nic nie zmienia w składaniu), obracanie zawiasu 4610-00 (może kiedyś do wysięgników „niegotowych” przy przebudowach).
- Ostatni commit z tym stanem: zob. `git log` na `siec-trakcyjna` (sesja 17.10 kończy się commitem „Notatki: zrzut stanu 21:55”), zmergowany do `wszystko`, oba wypchnięte. Kod zmieniony od builda Jana z ~21:20 tylko w `world/catenary_scene.cpp` (obniżanie zaczepu ukośnika przy 25 kV) – Jan przebudował i obejrzał (4050 OK); dane i sceneria na G: aktualne (md5 niżej).
- Do zrobienia dalej: teowniki (stary `kolprojekt1.pdf`, zakres stron od Jana), kotwy (źródło nieznane – zapytać Jana), inne słupy niż 1701, dobór karty z odległości, edytor (w tym przeniesienie wyeksportowanych punktów drugiego przewodu/liny `<rola>.wire.*` do danych przęseł). Ewentualnie: prawdziwe przesunięcia/kąty pary 6203-11 w 127x (teraz próbne ±0,13 m / ±5°), 105x wyk. 2 na ruchome ramiona na linkach (gdy Jan poda liczby).


Nowy czat zaczyna od tej sekcji, potem „Git i edytor”, „Peronowe 103x/104x” i KONCEPCJA.md (rodziny, kolejność). Dalej tylko w miarę potrzeby.

**Gdzie jest kod**
- Prawda o kodzie sieci: gałąź `siec-trakcyjna` w `github.com/Jano211/maszyna_` (od mastera MaSzyna-EU07 c7f9796 z nowym edytorem). Ostatni commit 52947c3 (poprawka `Traction.cpp:184`: parametr banku w masterze nazywa się `Geometrybank`, nie `Bank`).
- Gałęzie `bujanie` (885de9b) i `radio` (b4b1e6c) wypchnięte, jeszcze NIEKOMPILOWANE u Jana.
- Gałąź `wszystko` = `siec-trakcyjna` + merge `bujanie` + merge `radio` (bez konfliktów, 2026-10-17 01:20) – jeden exe ze wszystkim; ZBUDOWAŁA SIĘ u Jana w VS 01:31. Jan pracuje na `wszystko` (Fetch/Pull, Build). Zmiany robić na gałęziach tematycznych, potem `git merge` ich do `wszystko` i push obu.
- U Jana klon: `C:\MaszynaGit\maszyna_` (podpięty folder, GitHub Desktop, „For my own purposes”), build w `build\` (VS 2026 „Visual Studio 18 2026”, x64, Release, `eu07.slnx`). `siec-trakcyjna` ZBUDOWAŁA SIĘ 2026-10-17 01:13. Log kompilacji: `build\eu07.dir\Release\eu07.log` (UTF-8 z BOM) – czytać go samemu zamiast prosić Jana o wklejanie.
- Uwaga: lokalna gałąź Jana stoi na 944674d + ręcznie wgrany poprawiony `Traction.cpp` (Pull się nie udał). Przed następnym Pull: w GitHub Desktop Discard changes na zmienionych plikach, potem Fetch/Pull. Sprawdzić `.git\refs\heads\siec-trakcyjna` u Jana.
- `C:\Maszyna` = stare drzewo robocze Jana (bez commitów, baza 79bd0c8 + radio + bujanie + sieć). Pliki sieci w nim są identyczne z gałęzią (sprawdzone 2026-10-17 00:45); notatki .md są tam i na gałęzi takie same. Nowe zmiany kodu: commit + push na gałąź, Jan robi Pull; do `C:\Maszyna` już nie pisać kodu bez potrzeby.
- Robocza kopia repo w chmurze: `/home/claude/up/master` (remotes: origin = maszyna_, upstream = MaSzyna-EU07). W nowym czacie jej nie będzie – sklonować `Jano211/maszyna_` (aplikacja Claude na GitHubie jest zainstalowana, push działa) i `git submodule` NIE jest potrzebny do testów z `tests/catenary/build.sh`.
- Dane symulatora: `G:\Maszyna2510\data\traction_cantilevers.txt` (md5 b5d051277095948b177d1326165412da, CRLF) i `scenery\td_katalog.scm` (md5 94a63c14fbeaabe64f8a69f075d409c3, z parasolami 4670 i próbą 25 kV) – aktualne na 2026-10-17 21:50.

**Najbliższe kroki (po kolei)**
1. Jan: przebudować `wszystko`, exe do `G:\Maszyna2510`, obejrzeć `td_katalog` (rozjazdowe 10xx–12xx, parasole 4670 w ostatnim rzędzie). [stare, z 01:15: porównać ze starym exe scalone renderery i serializer scenerii; `bujanie` i `radio` są w `wszystko`.]
2. [ZROBIONE 17.10, patrz 3a–3d] Rozjazdowe: Jan modeluje zestawy 6206/6207/6208/6209 (+ 5270-3, 6301-3). „Trochę więcej roboty” niż myślał. Potem 106x, 109x, 126x/128x, 1267–1269/1287–1289, następnie 105x/125x/127x (lina z zaciskami), 102x (dwie sieci, „4ka”), teowniki, dobór karty, edytor wg KONCEPCJA_EDYTOR.md.
3. Wsporniki do 6207 i 6208 (Jan, 2026-10-17 11:53): prawdopodobnie tylko 4290 – inne tam nie pasują, szczególnie do dużych 6207. Wcześniejsze pytanie (01:02) było: z jakimi wspornikami (4240/4250/4260/4290) chodzą 6207 i 6208. Znane: 1061 – 6207-1 + 6207-2 (wyk. 1) i 6207-3 (wyk. 3/4) na 4290-5/-6. 6208 w odczytanych tabelach nie ma – szukać w tomie 3 (10xx s. 4–52, 12xx od s. 101) i tomie 2. Był pomysł OCR całego tomu 3 (`tesseract`, jest tylko `eng`) – Jan przerwał, bo przyszedł błąd kompilacji; wrócić, jeśli Jan dalej chce.
3a. Wykonania modeli ramion rozjazdowych 6206–6209 (Jan, 2026-10-17 12:46): wyk. 1 – jeden drut, normalnie; w razie potrzeby solver podpina do niego linkę. Dwa druty: wyk. 2 – klasyczne, pod uchwyt sztywny; wyk. 4 – pod linki: dwa osobne pręty, każdy z punktem obrotu w mocowaniu na drucie (4110), ustawiane pod odpowiednim kątem razem z linką odciągową do wysięgnika. Wzór: karta 1054 (tom 3 s. 29, przechylne, odsuw do słupa, sieć zewnętrzna, A 2,65–2,95). Dolny „wysięg” to lina 9811-3 (poz. 42) od 4050 przy nasadzie ukośnika, ramiona 6207 wiszą uchem ø14 na linie (zaciski 5270-3 + 6301-3, poz. 17/30); od uchwytu liny 4140 linka 9811-1 (poz. 41) w dół do obejmy 4210-2 na łuku ramienia (poz. 10 + 6301-1 + 6311-1). Wyk. 2 z karty (dwa druty, rozchodzą się w planie): 6207-1 + 6207-2, każde ramię ma własną 4210 i własną linkę, linki ~0,25 m od siebie wzdłuż liny nośnej (zaczepy 6301-1 + 5440-7 + 6311-1; 6309-3 w tabeli skreślone, wpisane ręcznie 5440-7(6)), 4110-1 ×2, linka 1,80 m. Wyk. 3/4 z karty: jedno 6207-3, linka w V od dwóch zaczepów co 0,25 m do jednej 4210 (2,60 / 1,60 m), 4110-1 ×1; wyk. 3 hk 1,70, wyk. 2/4 hk 1,20.
Odwzorowanie na modele Jana (moje odczytanie, 12:51): model wyk. 1 = jedno ramię (6207-3; 1054 wyk. 3/4, 1061 wyk. 3/4); model wyk. 2 = sztywna para pod uchwyt (1061 wyk. 1: 6207-1 + 6207-2 na 4290); model wyk. 4 = dwa osobne ramiona na linkach (1054 wyk. 2) – solver obraca każde wokół 4110 na drucie, aż jego punkt 4210 trafi pod swoją linkę, ucho idzie na linę 9811-3.
ZMIANA (Jan, 15:19): podwójne 6207 nie jako jeden sztywny model – zawsze dwa osobne ramiona (każde z własnym 4110 i punktami `cord_*`). W złożeniu sztywnym stoją w stałym położeniu (niżej), w złożeniu na linkach solver ustawia każde osobno.
Ustalenia 15:28 (Jan): 4110 jako osobny t3d, BEZ punktu `pin` – 4110 i ramię 6207 wstawiane w tym samym punkcie (zero obu modeli w tym samym miejscu); w ramionach `holder` i `cord_*`. W SZTYWNYM złożeniu pary (uchwyt sztywny, np. 1061 wyk. 1 na 4290; Jan 15:29) łapki mają stałe, NIERÓWNE przesunięcie: dłuższa 6207-02 +0,15 m w blenderowym +X i obrót +4,75° wokół Z; krótsza 6207-01 −0,13 m w −X i obrót −4,75° wokół Z (kąt ten sam, znak przeciwny). Pliki wg numeracji katalogowej (Jan 15:29 przenumeruje): 6207-01 krótsza (L 1435), 6207-02 dłuższa (L 1535), 6207-03 pojedyncze z prostym końcem.
Model `6207-01.t3d` (eksport 2026-10-17 15:14, LOD0–3): model wyk. 1 (jedno ramię) KOMPLETNY z 4110, zero w osi drutu jak w zestawach 11xx (Jan 15:17), ramię biegnie w +Y; `holder` (ucho ø14) Y 1,400 Z −0,006; górny prosty odcinek łuku Z 0,445 (oś rury), na nim `cord_nom` Y 0 (nad zerem), `cord_min` Y 0,826, `cord_max` Y −0,132 – zakres położenia obejmy 4210 z linką. Łuk wychodzi do Y −0,339, góra rury Z 0,464 (karta: 475). 5440-7 vs -6 bez znaczenia (Jan: modeli brak). Ucho: `holder` (Jan przemianował z `mount` 15:18, jak w zestawach 11xx).
3b. PRÓBA 6207 (2026-10-17 ~15:45): 1061 wyk. 1 w danych na próbę (`inner_push` jak 108x, ukośnik 6001-3, odciąg 6002-2, wysięg 6001-4, 4290-06 + 4290-22, hk 1,70, zaczepy 1,90/−0,10). Nowy zestaw `6207-12` (kind arms) z `member` – składniki stawiane zamiast zestawu: 6207-01 + 4110-01 (X −0,13, yaw −4,75°), 6207-02 + 4110-01 (X +0,15, yaw +4,75°, Y o 0,1·cos 4,75° dalej od ucha), zero zestawu w połowie między drutami; oba ucha wychodzą w jednym punkcie (rozstaw uszu ~4 cm w X). Wysięg 0,5674 nad drutem (hole_6 w uchu, rura nad łukiem 6207). Dodane (15:52) wyk. 3 i 4: pojedyncze `6207-03` (komplet z 4110, zero w osi drutu, holder 1,40) na 4290-06 + 4290-21; wyk. 4 hk 1,30, ukośnik 6001-2, wysięg 6001-3, zaczepy 1,50/−0,10. 16:10: 1061–1066 wyk. 1/3/4 w danych (tabele s. 32–37: wyk. 1, 3 ukośnik 6001-(n+2), wysięg 6001-(n+3), wyk. 4 o numer niżej, odciąg 6002-(n+1)), składanka `inner_push_cords` = inner_push + nowy klocek `armcords`: obejma 4210-02 w `cord_nom` każdego ramienia (obrócona jak ramię), z jej ucha linka 4490-00 do liny nośnej – para: każde ramię pionowo do punktu ±0,125 m wzdłuż toru, pojedyncze: V do ±0,125 m. Linka ukośna 4500–4140 jak w 108x zostaje. Zaciski na linie nośnej (6301/6311/5440) bez modeli – linki kończą się w osi liny. Jan zgłosił (15:58), że „wszędzie linki idą te same 4490” i trzeba „przeskalować” – exe obsługuje `scale` z wpisu node model (AnimModel, renderery), więc długość powinna się zgadzać; dopytać, czy chodzi o grubość linek innych typów (9811-1, 9811-3). Kod: `member` w `cantilever_part` (catenary_cantilever.h) i w `hangarms` – przebudowa catenary_cantilever.cpp i catenary_scene.cpp. W `td_katalog` nowy rząd 106x (rząd 15), dalsze przesunięte o jeden.
3c. Ustalenia 16:13 (Jan): zamiast 6212 brać model 6202 (ten sam wymiar, różni się tylko otworem owalnym zamiast dwóch na śruby); zaciski 5270, 6301, 6311 (i 5440) ignorować – sama linka 4490-00 wystarczy. Przegląd części brakujących kart (OCR tabel tomu 3, 16:20): 105x – komplet (6207); 109x – komplet po zamianie 6212→6202 (1099 inna mechanika: 4280-3 + 4500 + lina 9811-3); 117x/118x – komplet (4240-2, 6201-1/-3, 4120-3); 125x/127x – komplet (6203-01, para 6205-02); 1267–1269 – brak 6206, 6209; 1287–1289 – brak 6206 (4280-7 w tabeli 1287 poprawione ręcznie na 4280-4); 102x (dwie sieci, bez ramion, 2× 4120-3 na wysięgu 6011) – brak 4760-1 (poz. 17, uchwyt na ukośniku) i 6506-1 (poz. 34, cięgno do 4210 na wysięgu). 6208 nie występuje w żadnej karcie 10xx–12xx.
3d. 2026-10-17 ~17:00 w danych nowe rodziny (rzędy td_katalog: 105x 15, 106x 16, 109x 18, 117x 23, 118x 24, 125x 30):
- 117x (1172–1176) i 118x (1181–1186), wyk. 1: składanki `swing_vee_wire_out` / `_in` = swing_vee + uchwyt 4120-03 drugiego (podniesionego) przewodu wprost na wysięgu 0,08 m od przewodu ramion (117x dalej od słupa, 118x bliżej). ZAŁOŻENIE: hk 1,30, zaczepy 1,50/−0,10 (karta: izolatory ~1,60). 117x: 6201-01 do słupa, rejestracja `117x` (rura 0,22, obejma 4210 nad przewodem ramion); 118x: 6201-03 od słupa, rejestracja 114x-5. Pasmo A z karty liczone do przewodu na 4120 – tu do przewodu ramion.
- 109x (1091–1098) wyk. 3/4: `swing_vee_pair` – dwa razy zestaw 6202-01 do tego samego przewodu, pierwszy do słupa na 4250-03, drugi (6212 → 6202) od słupa na drugim 4250-03; rejestracja `109x` (rura 0,2284, obejma −1,145). `hangarms` używa teraz nazw ról z argumentów (role arms_b…). 1099 – inna mechanika (4280-3, 4500, 6001-11/-14, lina 9811-3), jeszcze nie.
- 105x (1052–1056) wyk. 2/3/4 i 125x (1251–1254, 1257) wyk. 2/3/4: `rope_arms` – nowy klocek `setarms` (zestaw w osi przewodu bez wspornika, punkt `<rola>_holder`), lina 4490-00 od 4050 na ukośniku do ucha zestawu; 4050 na wysokości ucha, ale nie na izolatorze (nowy klocek `atleast`). 105x z linkami `armcords` (6207-12 / 6207-03), 125x bez linek (6205-02 / 6203-01). ZAŁOŻENIA hk: 105x wyk. 2,4 1,20 (1,40/−0,20), wyk. 3 1,70; 125x wyk. 2,3 1,70, wyk. 4 1,30. Długości lin wychodzą krótsze niż w tabelach (tabele z pętlami na zaciskach?).
- Poprawki 17:10 (Jan): 117x/118x to wyk. 1 → hk 1,70 (objaśnienia tomu 3 s. 53); zaczepy 1,50/−0,10 (izolatory ~1,60 z karty). Pasmo A jak na karcie – do przewodu na 4120-3: reach w danych przesunięty o −0,08 (117x) / +0,08 (118x) do przewodu ramion. Zaczep drugiego przewodu idzie do wyniku (`values` second_wire.y/.z, nowy klocek `export`), a przy zestawach z `member` – zaczepy przewodów ramion (`arms.N.wire.x/y/z`). DO EDYTORA: te punkty trzeba przenieść do danych przęseł (drugi przewód w przęśle naprężenia). 105x hk z rysunku – OK (Jan: „analogicznie”). Długości lin z tabel ignorować (tabela liczy z dużym naddatkiem).
- 1250 w danych (`rope_arms_mount`): lina z własnego zaczepu (mocowanie steady słupa) przez 7020; Jan: górny–dolny izolator 1,60 (wyk. 2, 3) / 1,20 (wyk. 4), górny–środkowy ~1,00. Przyjęte: hk jak 12xx (1,70 / 1,30), górny zaczep hk+0,20, ukośnik o 1,00 niżej, lina o 1,60/1,20 niżej (wychodzi 0,30 nad przewodem).
- 102x (1022–1026, wyk. 1 hk 1,30 / wyk. 2 hk 1,50) w danych (`double_net`, rząd 13): swing_vee bez ramion + dwa 4120-03 na wysięgu ±0,04 m wokół A (odczyt z rysunku), drugi 4050 na ukośniku 0,08 m dalej od słupa z pionowo wiszącym 4140 (lina drugiej sieci wypada wyżej, jak na rysunku 1022; `messenger_clamp_b.y/.z`, `wire_a`, `wire_b` w wyniku), wysięg podparty 6506 od 4760 na ukośniku do 4210 na wysięgu (pionowo, 0,15 m). Nowe klocki: `hangat` (uchwyt liny wiszący pionowo hakiem w punkcie), `across` (położenie na członie po Y), `hangto` (nieużywany: uchwyt na uchu w zasięgu – druga lina na tej samej wysokości nie sięga ukośnika). ZAŁOŻENIE zaczepów: wyk. 1 1,30/−0,70, wyk. 2 1,40/−0,20. Plik modelu 6506 nazywa się u Jana `6505-01.t3d` (submodel 6506-01_LOD0) – w danych `6506-01`, Jan ma zmienić nazwę pliku.
- 1099 w danych (`inner_push_pair`, rząd 109x): wysięg 6001 od ukośnika (4070 + 4400), 4500-01 na końcu (karta: 4500-2 z odręczną uwagą, że powinno być 4500-1), linka V od 4500 do liny, 6202-01 dwa razy na 4280-03 (do i od słupa). 4280-01/-03 w danych: zero na spodzie rury, ucho 0,196 m niżej.
- 6208 (Jan 17:20): pliki 6208-01/-02 (osobne ramiona, zero w osi drutu, 4110 osobno) i 6208-03 (komplet z 4110); para sztywna jak 6207: 6208-01 −0,13 m / −4°, 6208-02 +0,15 m / +4° – w danych zestaw `6208-12`. W tomach 1–4, 6, uzupełnieniach i erracie OCR nie znalazł 6206–6209 poza tomem 3, a 6208 nie ma też w tomie 3 – Jan kazał przestać szukać; schematów z 6208 brak. UWAGA: `6208-03.t3d` ma dodatkowy submodel `6208-03` (bez _LOD) z tą samą siatką co LOD0 – podwójne rysowanie, Jan ma usunąć.
- 6212-01 (model Jana 17:43, bez uchwytu przewodu, holder jak 6202) – podmieniony w 109x i 1099 (rola arms_b).
- 6206 (Jan 17:43): 6206-01/-02 = pojedyncze stałe, komplet z 4110; 6206-11/-12 będą ruchome pod osobne 4110 (1287–1289), obrót o stały kąt, „góra 5°”, ok. 15 cm zapasu w każdą stronę – liczby Jan poda. 1267–1269 wyk. 3/4 w danych (`inner_push_vee` = inner_push + linka V od 4500; 6206-01 od słupa na 4280-03, rura wysięgu 0,2811 nad drutem); wyk. 2 (para 6209) czeka na 6209.
- 1287–1289 wyk. 3/4 w danych (17:59): para 2× 6206-11 (ruchome 6206-1 pod osobne 4110; tabela kart: 2× 6206-1) – jedno +0,13 m / +5°, drugie −0,14 m / −5° (Jan), zestaw `6206-1111`, na 4280-04 (rura wysięgu 0,3052 nad drutem), `inner_push_vee`. Rury jak 1267–1269. 6206-12 (ruchome 6206-2) w danych, na razie nieużywane.
- 127x (1270–1274, 1277) wyk. 3/4 w danych (18:05): para ruchomych 6203-11 pod osobne 4110 (zestaw `6203-1111`) NA PRÓBĘ ±5°, ±0,13 m w X (Jan: „spróbuj”) – ucha wychodzą ok. 10 cm od siebie na linie; rury/hk jak 125x, 1270 jak 1250 (lina z własnego zaczepu). 6206-01 po reeksporcie: holder Z 0,0792 (rura 1267 0,3052).
- 19:18 (Jan): pozioma lina ramion (105x/125x/127x) obrócona o 90° wokół własnej osi; przy parach ramion dwie osobne liny, każda do ucha swojego ramienia – nowy klocek `armropes <lina> <od>` zamiast `stretch rope …` (role rope, rope.2).
- 19:25 (Jan): poprawione 6207-01/-02 i 6208-01/-02 – punkty `cord_*` (obejma 4210) i `holder` mają teraz składową X (−0,005…−0,012). Dane: nowe słowo `pointx <nazwa> <x>` w części (pole `points_x` w `cantilever_part` – zmiana nagłówka catenary_cantilever.h); `armcords` (4210) i `armropes` (ucho) biorą X pod uwagę. 6207-03 i 6208-03 bez zmian (X = 0).
- 19:35 (Jan): 120x – przewody na 4120-3 wprost na wysięgu (`swing_vee_contacts`): wyk. 1, 2 dwa ±0,04 m wokół A, wyk. 3, 4 jeden w A; rura 0,0519 nad drutem, obejma 4210 linki V 0,14 m za A (rysunek 1201); ZAŁOŻENIE zaczepów: górny na hk (1,70 / 1,30), dolny −0,30 (z −0,10 4050 wysięgu siadał na izolatorze). 1250/1270: zaczep liny minimalnie nad uchem ramion (0,0219 + 0,05), górny = lina + 1,60 / 1,20, ukośnik o 1,00 niżej od górnego (Jan: izolator liny był za mocno przechylony).
- 20:04 (Jan): 6209 jest też w 126x – karty 1260–1266 (OCR): wyk. 3, 4 6206-1 na 4260-1, wyk. 2 para 6209-1 + 6209-2 na 4260-2. Wcześniej 126x było w danych bez ramion (arms_for nie obsługiwał grupy 126). Teraz wyk. 3/4 z 6206-01 na 4260-01, rejestracja `126x` (rura 0,288, obejma 4210 −1,35, za wspornikiem); wyk. 2 czeka na 6209-01/-02 (sztywna para, liczby od Jana). 6209-03 (pojedyncze, komplet z 4110, holder 1,20/0,04) – w kartach tomu 3 nie występuje.
- 20:12: 6209-02 (Jan) = sztywna para 6209-1 + 6209-2 w jednym modelu z 4110 (holder 1,23 / 0,03). W danych: 126x wyk. 2 na 4260-02 (rejestracja `126x-2`, rura 0,2388) i 1267–1269 wyk. 2 na 4280-04 (`1267-2`, rura 0,256). Wszystkie karty 10xx–12xx z tomu 3 są teraz w danych.
- (stare) - Jeszcze nie: 1270 i 127x (Jan robi dedykowane 6203 + 4110 do składania), 127x (dwa ramiona 6203 rozchodzące się w planie – nieznany rozstaw/kąt), 1099, 102x, 1267–1269, 1287–1289 (modele 6206, 6209, 4760, 6506).
4. Rozstaw drutów przy 6207/6208 = 10 cm tylko przy wysięgniku (założenie Jana), w przęśle 8 cm – szczegóły w „Ustalone zasady”. 6206 na karcie: L 1240/1400 – różnica 160 mm, Jan potwierdził 16 cm (2026-10-17; wcześniejsze 14 cm to pomyłka). W 126x/128x jest tylko 6206-1.

**Potwierdzone przez Jana 2026-10-17 12:03:** 1036 na 6010-3 zostaje; peronowe – wszystkie złożenia pasują, obrót 7020 zostaje jak jest; 4500-01 jako obejma na rurze w 100x i 7100-01 w 1005 – OK. Drugi typ peronowych (Bobry) – nie robimy, brak dokumentacji; wrócić, jeśli Jan coś wygrzebie.

**100x/101x – pozioma rura 6003 zamiast 6002 (Jan 2026-10-17, próbnie):** 6002 ma w modelu wyeksportowany sworzeń do 4400, a pozioma rura w 100x/101x (z 4050 + 4140) z 4400 się nie łączy. 6003 ma te same wymiary i punkty (jeden dodatkowy). Zmiana w `gen_cantilevers.py` (rola `strut` 6003-05…08), rozpora/odciag zostaje 6002 (idzie do 4400-01). 6003 nie ma długości 3,09 m (odpowiednik 6002-11) – Jan może dorobić; w 100x/101x niepotrzebna. To samo w 07xx (Jan, 12:34): pozioma rura 071x (z 4050) i 079x (z 4120) też 6003-03…08, odciągi 6002. Test solvera: ostrzeżeń „strut too short” 27 → 7, porównanie ze złożeniami z Blendera bez zmian.

**Strony kart części (tom 5, `z- KATALOG 5 -z.pdf`, 226 s.):** 6160 s. 130, 6201–6209 s. 132–140 (6206 s. 137, 6207 s. 138, 6208 s. 139, 6209 s. 140), 6212 s. 141, 6301–6316 s. 142–152, 6401–6421 s. 164–170, 6503–6531 s. 171–179, 6601 s. 180. Numer karty w prawym dolnym rogu (skan, bez tekstu).

## Jak pracować z dyskiem Jana

- Źródła exe: od 2026-10-17 gałąź `siec-trakcyjna` w `Jano211/maszyna_`, u Jana `C:\MaszynaGit\maszyna_` (patrz START TUTAJ). Stare `C:\Maszyna` bez commitów. Jan nie zna Gita – prowadzić krok po kroku przez GitHub Desktop.
- Podpięte foldery: `C:\Maszyna`, `E:\maszyna-sim` (symulator), `C:\Users\jan_c\Desktop\scenery`, `E:\MaszynaProjekty\Siec\Nowe`.
- Nie ma powłoki na komputerze Jana: nie da się u niego uruchomić gita ani kompilacji. Kompiluje Jan w Visual Studio; wynik czytać z `build\eu07.dir\Release\eu07.log`. Podpięte foldery mogą się zmieniać – sprawdzić `get_device_info`.
- Tłumaczenia: po każdej zmianie `lang/editor_pl.po` wgrać go też do `G:\Maszyna2510\lang\editor_pl.po` (CRLF; symulator czyta stamtąd, Jan 31.10: „co rusz po angielsku nowe ficzery”).
- Zapis plików: zawsze z NOWEGO folderu w `/mnt/user-data/outputs/` (np. `exe_v16/...`). Ponowne użycie tej samej ścieżki raz dostarczyło starą treść, a Jan kompilował 30 minut na darmo. Po każdym zapisie sprawdzić rozmiar lub treść pliku na dysku.
- `world/Traction.h`, `utilities/Globals.h`, `application/editormode.h` ruszać tylko, gdy naprawdę trzeba (przebudowa ok. 30 minut); od 2026-10-22 narzędzie sieci siedzi w `application/editormodecatenary.h/.cpp`. Stan przęsła siedzi za `std::shared_ptr<catenary_span>`, ustawienia w `world/catenary_span.h`.
- Nowy plik `.cpp` trzeba dopisać do `CMakeLists.txt` i Jan musi odświeżyć projekt.

## Co jest zrobione (w `C:\Maszyna`)

| Plik | Co robi |
|---|---|
| `world/catenary_solver.*` | Fizyka: lina nośna jako cięgno z obciążeniami od wieszaków, Y jako jedna lina od zacisku do zacisku przez podporę (`join_y`), przęsło bez wieszaków (`solve_free_span`). |
| `world/catenary_network.*` | Rejestr typów sieci (`data/traction_<symbol>.txt`, `data/traction_tables.txt`), geometria przęsła, linie, bryły (`build_solid`), Y w planie jako krzywa Béziera (`y_plan_offset`). |
| `world/catenary_span.*` | Spina `TTraction` z powyższym: `catenary_span_assign`, `_lines`, `_solid`, `_metal`; ustawienie `CatenarySettings.solid_range`; materiały miedź/mosiądz/aluminium w trzech stanach, opcjonalny plik `data/traction_materials.txt`. |
| `world/catenary_suspension.*` | Parser pliku podwieszeń i rejestr konstrukcji wsporczych. |
| `world/catenary_scene.*` | Dyrektywa `catenary <plik> endcatenary` w scenerii, wiązanie podwieszeń z modelami słupów i przęsłami po nazwach. Na razie bez rysowania. |
| `world/catenary_cantilever.*` | Solver wysięgnika (2026-10-11 wieczór): katalog z `data/traction_cantilevers.txt` (części, zestawy ramion odciągowych, schematy kart 1110–1147), złożenie wysięgnika w jego własnym układzie. Samodzielny, jeszcze niewpięty w `catenary_scene` ani w rysowanie. |
| `world/Traction.cpp/.h` | W `.h` tylko wskaźnik `m_catenaryspan`. W `.cpp`: słowo `type <symbol>` po `vis`, linie z solvera, eksport. |
| `rendering/opengl33renderer.cpp`, `openglrenderer.cpp` | Bryły drutów i osprzętu w pobliżu kamery, z włączonym zapisem głębi tylko na czas tych rysowań. Trzeci renderer (NVRHI) celowo nieruszany. |
| `shaders/mat_wire.frag` | Kopia `mat_colored.frag` z metalicznością z `param[1].y`. Musi trafić do `shaders` symulatora. |
| `utilities/Globals.*`, `application/driveruipanels.cpp` | `catenary.procedural`, `catenary.solidrange` w ini oraz suwak zasięgu pod F12. |
| `simulation/simulationstateserializer.cpp` | Wywołania `catenary_scene_clear/load/resolve`. |

Jan potwierdził: kompiluje się, widać linie i bryły. Niepotwierdzone po kompilacji: zapis głębi, plik materiałów, wczytywanie pliku podwieszeń, ostatnie wartości kolorów.

## Ustalone zasady

- **Przęsła** zostają jako `node traction` z dopiskiem `type <symbol>` (stare exe pomija go po cichu). Przęsło z odstępem wieszaków 0 to odcinek do kotwy lub naprężacza: liny i druty według typu, bez wieszaków i bez Y.
- **DamageFlag:** 0 nowa, 2 przejściowa, 1 zaśniedziała, 128 zerwana.
- **Y** rysuje się tylko wtedy, gdy oba sąsiednie przęsła go mają (ten sam typ Y, końce lin w tym samym punkcie z tolerancją 5 cm).
- **Dwie liny nośne** (typy 2C120-2C-3 i -4): liny jedna nad drugą co 4 cm, wieszaki na dolnej, łączniki między linami w każdym punkcie wieszaka poza strefą podpory. `y_junction_drop` 0,04 tylko dla -4.
- **Rozstaw drutów jezdnych** 8 cm (potwierdzone przez Jana). Wyjątek: w złożeniach z ramionami 6207 i 6208 rozstaw 10 cm (Jan, 2026-10-17 00:48). Karty tomu 5 (s. 137–140; 6201–6205 s. 132–136): wszystkie cztery ramiona kończą się płaskownikiem z dwoma otworami ø12 co 40 mm (20 mm od końca) pod uchwyt przewodu, przy słupie ucho ø14. Długości L wyk. 1/2/3: 6206 1240/1400/– („rozjazdowe”), 6207 1435/1535/1435 („łukowe”), 6208 1480/1580/1480 („rozjazdowe”), 6209 1200/1280/1200 („łukowe”). Różnica wyk. 1 i 2: 6207 i 6208 – 100 mm (zgadza się z 10 cm Jana), 6209 – 80 mm, 6206 – 160 mm. Wyk. 1/2 mają koniec przy uchu odgięty, wyk. 3 prosty. Ustalone (Jan, 00:53, założenie): 10 cm tylko przy wysięgniku, w przęśle druty wracają do 8 cm. Do zrobienia przy 105x/106x/125x/127x: rozstaw drutów na końcu przęsła brany z wysięgnika (punkty uchwytów z modelu zestawu), przejście do rozstawu typu sieci na pierwszych wieszakach.
- **Typ wieszaka** (pojedynczy/podwójny, karty 0570–0579): nie wiadomo, który gdzie; zostaje pojedynczy naprzemienny, docelowo ustawienie w pliku typu.
- **Plik podwieszeń:** w scenerii `catenary <plik> endcatenary`; w pliku wpisy
  `node <max> <min> <nazwa> suspension support <model> scheme <karta> <wyk> messenger <przęsła> contact <przęsła> insulators … override <rola> <część> skin <skórka> endsuspension`, plus domyślne `skin` na poziomie pliku.
- **Rejestr konstrukcji:** `support <ścieżka modelu> { type: …; height: …; width_base: …; width_top: … }`.
- **Słup:** zero modelu na wysokości główki szyny; jeśli słup stoi po stronie +Y równolegle do toru, czoło jest po −X.
- **Pasmo A z katalogu** jest mierzone do czoła słupa RAZEM z mocowaniem; zespoły kończą się na izolatorze, mocowanie dodaje ok. 20 cm (Jan: „chyba"). Karta 0738 jest podejrzana (prawdopodobnie błąd w katalogu).
- **Tekstury:** jedna skórka na cały wysięgnik (ok. 3 skórki), ok. 5 dla konstrukcji wsporczych. Osprzęt drutów to brąz/mosiądz/miedź; ocynk tylko na wysięgnikach.
- **Nazwy przęseł:** propozycja `l<linia>_<tor>_<nr>`; nowy edytor 3D wbudowany w exe (piszą go inni) ma nadawać je sam.
- **Na później:** wyciąganie liny nośnej na zewnątrz łuku (pod nowy edytor), NVRHI, proceduralne inne linie (LPN).

## Modele części (ustalone 2026-10-11)

- Format t3d, jedna część w pliku nazwanym numerem katalogowym (`7100-1.t3d`). Tekstura `siec_trakcyjna\siec`; skórkę podmienia kod przy składaniu.
- Punkt zerowy w głównym zaczepie, część biegnie w −Y. Sworzeń ucha wzdłuż lokalnej osi X; to wyznacza obrót wokół osi.
- Puste obiekty są eksportowane jako submodel `Type: Mesh` z `NumVerts: 0` i samym przesunięciem, jako dziecko siatki. Nazwy: rury i izolatory `end`; mocowania do słupa `mount`; głowica 4500 `stay`, `rope`; 4400 `pin_1..pin_5`; uchwyty rur `end`; zaciski wieszaków 5420/5440 `eye`; 5430 `upper`.
- `end` to oś połączenia, nie koniec bryły (bryła może wystawać dalej i nachodzić na następną część). Jan nie potwierdził jeszcze tej interpretacji ani konwencji osi X; dopytać przy następnych częściach.
- Sprawdzone i przyjęte: `7100-1` (1988 trójkątów, `end` 0,3224 m), `7010-1` (2204, 0,3200 m), `7020-1` (2010, 0,3200 m). Bez LOD-ów (`MaxDistance: -1`); docelowo LOD-y jako submodele z zakresami odległości.
- Wierzchołek w t3d ma 12 liczb: pozycja, normalna, UV, styczna. Wczytanie tych plików w exe nie było testowane.
- Jan miał kłaść części w `C:\Users\jan_c\Desktop\scenery\siec_trakcyjna\` (podfolder do ustalenia).

## LOD-y części i punkty łączeń (ustalone 2026-10-11 wieczór)

- Fazy LOD to osobne submodele z dopiskiem w nazwie: `<numer części>_LOD<n>`, np. `4400-1_LOD0`. Ciężkie części mają fazy 0–4 (najwyżej do 5), drobnica 0–2 (poniżej ok. 20 trójkątów kolejnych faz Jan nie robi).
- Jan nie wpisuje dystansów w Blenderze. Exe ma je nadać samo po wczytaniu części: rozpoznać fazę po końcówce `_LOD<n>`, ustawić `fSquareMinDist`/`fSquareMaxDist` submodelu (pola publiczne w `TSubModel`, `model/Model3d.h`) z rozmiaru bryły, ostatniej fazie dać dystans znikania; opcjonalna tabela poprawek w pliku danych. Do zrobienia razem z rysowaniem wysięgnika, na prawdziwej części z fazami.
- Puste obiekty z punktami łączeń (`end`, `eye`, `pin_1`…) w częściach z LOD-ami leżą luzem na najwyższym poziomie modelu, nie pod żadną fazą. W części bez LOD-ów byłyby dziećmi głównej siatki. Exe ma szukać ich w obu miejscach.
- Układ części (ustalone z Janem na 4400): model jest ułożony tak, jak część siedzi w wysięgniku o poziomych rurach (Y do konstrukcji, Z w górę, sworznie wzdłuż X), zero w głównym zaczepie; solver obraca część wokół X tylko o różnicę kierunku. Stąd 4400 biegnie od ucha w +Y, izolatory w −Y. Pełna lista kierunków spoczynkowych jest na początku `catenary_cantilever.h`; dla uchwytów (4050 ucho w −Z, 4070 sworzeń w +Z, 4210 śruba w +Z, 4140 wisi w −Z) i linki 4490 (od dolnego zaczepu w +Z, skala w Z) Jan przyjął tę listę „na ten moment" (2026-10-11) i według niej eksportuje resztę części.
- Sprawdzone modele w `G:\Maszyna2510\models\siec_trakcyjna\components`: `4400-1`, `4400-2` (zero w osi ucha, `pin_1..pin_5` 140–340 mm od ucha, licząc od ucha; długość 440 / 375 mm, zgodnie z kartą 25-4400; fazy `_LOD0.._LOD2`), izolatory `7100-1`, `7010-1`, `7020-1`. Punkty `pin_*` mają Z = −2,5 mm (zgłoszone Janowi).
- Sprawdzone później tego dnia (wszystko zgodne z kartami tomu 5): rury `6001-01..14` (zero w osi otworu, `end` na wolnym końcu, L − 30 mm), `6002-01..11` (`end` w osi drugiego otworu, L − 60 mm, sworzeń przy `end` wzdłuż Z), izolatory `7100-1` (`end` 330 mm, karta 35-7100; w danych solvera poprawione z 322,4), `7020-1` (320 mm), `7010-1` (320 mm, całość 422 mm). Zero każdej rury 6001/6002/6003 wypada w punkcie `end` izolatora. Odręczne „380" na karcie 30-7010 to błąd (nie mieści się w 422 mm; plastikowy odpowiednik w `Chorwacja.pdf` też ma 320) — nie używać.
- Izolatory plastikowe (ustalenie Jana): modeli jeszcze nie ma i nie mieszczą się na wspólnym układzie UV, więc pójdą na osobnej teksturze i tylko w rendererze z instancjonowaniem (GL 3.3). Tam, gdzie wysięgnik jest sklejany w jeden model (pozostałe renderery), zostaje ceramika; podmiana izolatorów ma być tam po prostu pomijana. Skórka wysięgnika nie dotyczy więc izolatorów plastikowych.
- Stan modeli wieczorem 2026-10-11 (folder `components`, wszystkie sprawdzone z kartami tomu 5): `4050-01` (`eye` 70 mm w −Z), `4070-01` (`eye` 83 mm w +Z), `4140-01` i `4150-01` (zero w osi liny nośnej, `hook` nad nią, `end` pod nią: 66,6/35,7 i 57,0/33,7 mm), `4210-01/-02` (`eye` 32 / 41 mm), `4400-01/-02`, `4490-00` (linka uniwersalna spoza katalogu, 1 m w +Z, skala w Z), `4700-01` (zero od strony mocowania, `eye` 48 mm w −Y), `6001-01..14`, `6002-01..11`, `6007-01..14` (odmiana 2, bez dawnego dopisku `-2`), izolatory `7100-01`, `7010-01`, `7020-01`. Nazwy plików mają teraz wszędzie dwucyfrowy numer wykonania; mapa starych nazw ze złożeń jest w `gen_cantilevers.py` (RENAMED). Brakuje jeszcze `6011`, `6111` i ramion odciągowych z uchwytami.
- Kierunki sworzni (ustalenie Jana): izolator odciągu `7020` wiszący na szekli `4700` trzeba obrócić o 90° wokół własnej osi, żeby jego widełki przyjęły ucho cięgna `6007` (ucha cięgna mają otwór w Z). Solver robi to sam, gdy schemat ma szeklę. `7100` i `7010` obrotu nie potrzebują; nie potrzebuje go też `7100` u góry wysięgnika nieprzechylnego (bez szekli).
- **DO SPRAWDZENIA w symulatorze, gdy wysięgnik pierwszy raz się narysuje (Jan prosił, żeby o tym pamiętać):** obrót izolatora `7020` na szekli. Solver obraca go o +90° wokół własnej osi (`roll_quarter` w `catenary_cantilever.cpp`); obejrzeć z bliska, czy widełki obejmują ucho cięgna `6007` i czy łeb sworznia jest po właściwej stronie. Jeśli nie, zmienić na −90°.
- Karty 10xx i 12xx Jan NIE będzie składał w Blenderze: solver ma je złożyć z kart i z punktów łączeń w modelach. Przed robieniem punktów w częściach spoza 11xx trzeba przeczytać te karty (tom 3) i dać Janowi listę części z wymaganymi punktami. Ramiona odciągowe (4240/4250/4260, 62xx, 4130, 4110) też mają dostać punkty łączeń, żeby dało się je liczyć zamiast przenosić z Blendera.

## Solver wysięgnika (stan 2026-10-11 wieczór)

- Wejście: schemat (karta + wykonanie), punkty zaczepu izolatorów przy konstrukcji (odciąg, ukośnik, przy kartach xxx0 także wysięg pomocniczy) i oś liny nośnej, wszystko w układzie wysięgnika: zero w osi przewodów jezdnych, Y do konstrukcji, Z w górę, X wzdłuż toru. Wyjście: lista „rola, część, położenie, obrót 3x3, skala" plus ostrzeżenia.
- Mechanika: uchwyt liny 4140 wisi na uchu uchwytu 4050 w jednym skosie z linką do obejmy 4210; ukośnik jest styczny do okręgu ucha (70 mm); odciąg (izolator 7020 + cięgno 6007 + końcówka 4400) jest prostą od zaczepu do sworznia uchwytu 4070 (83 mm od osi rury), długość skokowo otworami 4400 (140–340 mm od ucha, co 50), uchwyt 4070 dosuwany po ukośniku do odstępu 0,10–0,30 m od 4050 (zalecane 0,15); wysięg pomocniczy 6011 wisi hakiem na uchu dolnego 4050 na wysokości z zestawu ramion, 6111 idzie od własnego izolatora 7010. Obejma 4210 cofa się na koniec wysięgu pomocniczego, gdy ten nie sięga miejsca nominalnego.
- Wymiary części są z kart tomu 5 (30-6001, 30-6007, 36-6011, 56-6111, 25-4400, 25-4050, 23-4070, 30-4140), nie ze złożeń. Ze złożeń wzięte: dobór rur do kart, wysokości zaczepów, zestawy ramion odciągowych (stałe względem drutów, w układzie części z projektów Blendera) oraz `rope` 0,087 m dla 4140 i ucho 0,041 m dla 4210.
- Plik `data/traction_cantilevers.txt` i wzorzec `cantilever_ref.txt` generuje `etap0/gen_cantilevers.py` (uruchamiać z `tests/catenary`). Plik danych musi trafić do `data\` symulatora, gdy solver zostanie wpięty.
- Wynik testu na 163 złożeniach 11xx: karty „do słupa" (111x, 113x) kąt ukośnika śr.kw. 0,07°, uchwyt główny 0,5 cm, dolny uchwyt i hak 0,4 cm; karty „od słupa" (112x, 114x) uchwyt główny ok. 7 cm, bo w Blenderze 4140 wisi pionowo, a solver ustawia go w skosie linki (tam ok. 40°). Odciąg w złożeniach był dopasowany na oko, stąd 4–13 cm różnicy na 4070/4400.
- Z przemiatania odległości: części z kart składają się bez ostrzeżeń, gdy zaczepy izolatorów są od ok. 15 cm przed dolną granicą pasma A do ok. 10 cm za nią. To zgadza się z mocowaniem głębokości 15–20 cm (pasmo A liczone do czoła słupa).
- Nie zrobione: karty 07xx, 10xx, 117x–118x (nieprzechylne), izolatory 25 kV, dobór karty z odległości z uwzględnieniem mocowania, mocowania do słupa, wpięcie w `catenary_scene` i rysowanie.
- Do potwierdzenia przez Jana: układy części (opis na początku `catenary_cantilever.h`), długość modelu linki `4490-0` przy skali 1, czy części zestawów ramion (4240/4250/4260, 62xx, 4130, 4110) będą eksportowane w tym samym ułożeniu co w projektach złożeń, numeracja `pin_1..pin_5` w 4400 (solver liczy otwory od ucha).

## Wysięgniki w exe: pierwsza wersja, bez słupów (2026-10-11 późny wieczór)

Jan chciał najpierw sprawdzić samą koncepcję i wydajność, bez konstrukcji wsporczych. Zrobione, ale w Visual Studio jeszcze NIE kompilowane (solver sam się u Jana kompilował; nowe są: wpięcie w scenerię i zmiana w `Model3d.cpp`):

- **Wpis z punktami wprost** w pliku podwieszeń: `node <max> <min> <nazwa> suspension scheme <karta> <wyk> at <x y z> [rope <x y z>] attach <x y z> endsuspension`. `at` = oś przewodów jezdnych przy podwieszeniu, `rope` = oś liny nośnej (bez niej lina jest nad przewodami na wysokości konstrukcyjnej schematu), `attach` = pion przez zaczepy izolatorów (wysokość bez znaczenia). Taki wpis nie potrzebuje `support` ani przęseł. Wpisy z `support` i przęsłami nadal są tylko wiązane po nazwach, wysięgnik z nich jeszcze nie powstaje.
- `catenary_scene_resolve` dla wpisu z punktami: liczy płaszczyznę wysięgnika (kierunek poziomy od `at` do `attach`), woła `solve_cantilever`, a każdą część wstawia przez `simulation::State.create_model` jako zwykły egzemplarz modelu (wpis `node ... model 0 0 0 0 <plik> <skórka> angles ... [scale ...] endmodel` + położenie). Instancjonowanie i LOD robi istniejący renderer. Katalog `data/traction_cantilevers.txt` czytany przy pierwszym użyciu; ścieżka modeli części z wpisu `models` w tym pliku (`siec_trakcyjna/components/`).
- Przeliczenie na układ scenerii (`cantilever_to_scene` w `catenary_cantilever.cpp`): symulator przy wczytaniu t3d odwraca X i zamienia Y z Z, a kąty `angles` składa jako Ry·Rx·Rz; sprawdzone rachunkowo w `test_cantilever` (różnica 1e-16 m), w symulatorze jeszcze nie.
- **Dystanse LOD** (`assign_lod_ranges` w `model/Model3d.cpp`, wołane w `LoadFromFile` PO `Init()`, żeby był promień modelu i żeby zakresy nie trafiały do e3d): submodele głównego poziomu nazwane `<nazwa>_LOD<n>`, którym model zostawił zakres domyślny, zmieniają fazy na 10, 20, 50, 150, 200 m; ostatnia faza części znika na 400 m, gdy model mieści się w promieniu 0,5 m od zera (drobnica, izolatory), a na 500 m dla większych (rury, linka). Progi po pierwszej próbie w symulatorze: Jan chciał drobnicę dwa razy dalej niż 200 m i duże części do 500 m. Działa wyłącznie dla modeli ze ścieżką zawierającą `siec_trakcyjna/` (Jan: inne modele mogą mieć dopiski `_LOD` z ręcznie wymuszonymi zakresami).
- Zestawy ramion odciągowych nie są rysowane: w pliku danych zostały same `tube` i `clamp`, bo Jan zrobi każdy zestaw jako jeden model (zero w osi przewodów jezdnych, punkt `tube` w osi rury). Do ustalenia nazwy tych modeli.
- Uwagi solvera idą do logu przez `WriteLog`, każda treść raz; błędem (`ErrorLog`) jest dopiero wysięgnik, którego nie da się złożyć.
- **Sceneria próbna** w tym folderze: `td_wys.scn` + `td_wys.scm` (69 wysięgników w miejscach dawnych słupów `sb165`, słupy usunięte) oraz `td_wys2000.scn` + `td_wys2000.scm` (te same wpisy powielone 29 razy co 12 m w bok, 2001 wysięgników, ok. 26 tys. części) do próby wydajności. Generuje je `gen_td.py` z `td.scn`. Zaczepy izolatorów stoją 30 cm przed osią dawnego słupa: wartość tylko na próbę. Karty: 1112/1114 (do słupa), 1122/1124 (od słupa), wykonanie 1.
- Do symulatora trzeba skopiować: `data/traction_cantilevers.txt` i `data/traction_supports.txt` do `data\`, pliki `td_wys*` do `scenery\`.

## Wysięgnik na słupie (2026-10-13 00:30, pierwsza wersja)

- Wpis podwieszenia z punktami może zamiast `attach` mieć `pole <typ> x y z` (oś słupa na wysokości główki szyny). `solve_cantilever_on_pole` (`world/catenary_cantilever.*`) liczy wtedy zaczepy z mocowań: wysokości ze schematu, oś śrub odciągu najwyżej `mount_max` słupa, czoło słupa z głębokości na wysokości mocowania, punkty `axis`/`eye` i zawias z danych; szekla 4700 wisi na uchu pręta 4620-00, zaczep izolatora odciągu liczony w dwóch przebiegach wzdłuż odciągu. Do części dochodzą: słup (własna ścieżka modelu w `cantilever_placement::model`), mocowania, tyły na tylnej ścianie słupa, zawias 4610-00 w `axis`, pręt 4620-00 w `eye`. Na razie zawias i mocowania stoją prostopadle do słupa (bez obracania głowicy).
- Dane: `mount 46x0-NN axis|eye y z [hinge część y z] [rod część] [back część] endmount`, `pole 1701 model … top 7.46 length 8.75 depth 0.175 0.385 mount_max 7.30 strut 4610-03 stay 4620-03 steady 4630-03 endpole` (generator `etap0/gen_cantilevers.py`).
- `td_wys.scn` / `td_wys2000.scn`: słupy 1701 w miejscach starych sb165 (oś −2,313), główka szyny 0,2 m (5,6 m pod przewodem), karta z odległości do czoła słupa. Przy przewodzie 5,6 m i hk 1,7 m mocowanie odciągu schodzi z 7,50 m na 7,30 m (uwaga w logu, raz na kartę).
- 4670 w exe (2026-10-17): `umbrella_mounts` wypełnia obie strony (`shared` + zbiór ról `nuts`); kandydaci: ta sama rola po obu stronach (nakrętki po drugiej stronie) oraz ukośnik/odciąg na krzyż (4670: śruby 4610-NN przy ukośniku, nakrętki 4650-NN przy odciągu), w granicy `umbrella_spread`, od najmniejszej różnicy, każde mocowanie raz. Test w `test_cantilever.cpp`.
- Nie zrobione: inne słupy, wybór wykonania mocowania z typu słupa poza 1701, wpisy z `support` i przęsłami. Odłożone (Jan, 2026-10-17): wysuw pręta 4620-00 zostaje na 180 mm (robić tylko, jeśli zmieni składanie wysięgnika); obracanie zawiasu 4610-00 pominięte, może się przydać do wysięgników „niegotowych” (niezłożone, poobracane w losowe strony przy przebudowach). Dawniej też: inne słupy, wybór wykonania mocowania z typu słupa poza 1701, wpisy z `support` i przęsłami.

## Uogólnienie solvera (przegląd kart 2026-10-13 00:40)

- Tom 3: 1000–1099 podwieszenia specjalne (przęsła naprężenia na łuku, skrócone itp.), 1100–1199 przechylne (wszystkie, łącznie z 117x–118x), 1200–1299 nieprzechylne. Wykonania 1–5 i pasma A jak w 11xx. Strony w tomie 3: 10xx s. 4–52, 11xx s. 55–98, 12xx od s. 101.
- 106x/109x/117x/118x/12xx (oglądane 1062, 1092, 1174, 1184, 1212, 1222): rama z poziomą rurą górną (poz. 22) od górnego mocowania, ukośnikiem (21) od dolnego mocowania do głowicy nad liną, poziomą rurą dolną (23) od trzeciego mocowania, cięgnem (41) między ukośnikiem/rurą górną a rurą dolną, ramionami odciągowymi (25/26) na rurze dolnej i uchwytem liny „max 0,30 m” jak w 11xx. 1013: rura pozioma dolna i ukośne cięgno od góry.
- Wniosek: zamiast osobnych solverów jeden składacz z klocków połączeń, kolejno (konstrukcyjnie), bez ogólnego układu więzów: mocowanie na słupie; człon z punktu w zadanym kierunku (rura pozioma) o długości z katalogu; człon z punktu do punktu (ukośnik do głowicy, cięgno między uchwytami); uchwyt na członie w zadanym miejscu albo w odstępie od innego; część wisząca uchem w linii z linką (4140); dobór skokowy (otwory, długości z typoszeregu); zestaw ramion w punkcie członu. Schemat w danych = kolejność klocków; 11xx po przeróbce ma się składać dokładnie jak dziś (test tc).

## Składacz z klocków (2026-10-13 wieczór, zrobione dla 11xx)

- `solve_cantilever` nie zna już żadnego wysięgnika: wykonuje klocki z bloku `assembly <nazwa> … endassembly` w `data/traction_cantilevers.txt`; schemat wskazuje blok słowem `assembly <nazwa>`. Opis wszystkich klocków jest w komentarzu nad blokami w pliku danych (generuje go `etap0/gen_cantilevers.py`, stała `ASSEMBLIES`).
- Klocki: `point`, `shift`, `side`, `line … toward|dir|along`, `hang` (część w linii z linką), `tangent` (człon styczny do ucha), `level` (położenie na członie dla zadanej wysokości), `project` (rzut z ograniczeniem do końca członu), `limit`, `window` (ostrzeżenia), `chain` (dobór skokowy długości otworami), `place`, `roll`, `stretch`, `registration`, `repeat <n> <punkt> … endrepeat` (pętla do ustalenia punktu). Argumenty bez spacji; wyrażenia z `+`/`-`, odwołania `<rola>.<pole>`, `<człon>.<położenie>`, `rules.<nazwa>`, punkt `<człon>@<wyrażenie>`.
- Bloki: `swing` (111x–114x, wysięg 6011 na haku) i `swing_steady` (11x0, wysięg 6111 na własnym izolatorze). Sprawdzone porównaniem z dawnym solverem: 14 670 przypadków (163 schematy × 15 odległości × 3 położenia liny, osobno i na słupie 1701) – części, obroty, skale, ostrzeżenia i wartości identyczne co do bitu. Zmieniły się tylko teksty ostrzeżeń (ogólne, z nazwą roli i położenia).
- Wynik ma `values` (np. `strut.overhang`, `stay_clamp.hole`, `cord.span`); stare pola `strut_angle` itd. są z nich wypełniane. `cantilever_input::points` przyjmuje dodatkowe nazwane punkty wejściowe (pod 12xx: trzy mocowania).
- Plik danych BEZ bloków `assembly` nie złoży żadnego wysięgnika (błąd „unknown assembly” w logu) – nowy `traction_cantilevers.txt` musi być w `data\` symulatora razem z nowym exe.
- Symulator w tej sesji: `G:\Maszyna2510` (tam są `data\` i `models\siec_trakcyjna`).
- Pierwsza kompilacja składacza 2026-10-13 20:15: kompiluje się, wysięgniki w symulatorze jak wcześniej (Jan).
- Karty 07xx (tom 2, Jan: „pojebańce”): wysięgniki na nietypowe wysokości konstrukcyjne, albo same niskie, albo bardzo wysokie. Przejrzeć razem z 12xx, zanim powstaną nowe klocki.
- Następnie: 12xx (i 106x/109x/117x/118x) – przeczytać karty tomu 3 od s. 101, dopisać brakujące klocki (rura pozioma z mocowania, cięgno między uchwytami), dać Janowi listę części z punktami łączeń.

- Parasole (Jan, 2026-10-13 20:07): przy mocowaniu regulowanym (opaska zaciskana na słupie na dowolnej wysokości, jak na 1701) oba wysięgniki parasola mają mocowania na TEJ SAMEJ wysokości (mocowania dwustronne 4640–4670). Przy mocowaniu bez regulacji (np. śruby hakowe, wyk. 1, 2) nie ma typowego parasola: to dwa osobne, całkowicie niezależne wysięgniki z mocowaniami jednostronnymi. Prawdopodobnie każdy słup może nieść parasol; wyjątki Jan zgłosi.
  Rozpoznanie po danych mocowania: wykonania z plikiem tyłu (03, 05, 07, 08, 10; opaska wokół słupa) = parasol na mocowaniach dwustronnych; 01, 02 (śruby hakowe) i 04 (słup bramki, regulowane w pionie, bez zależności skośnych) = dwa niezależne wysięgniki na mocowaniach jednostronnych; 06 (na konsoli 4890) = parasoli nie ma. ZROBIONE 2026-10-14 22:40 – opis niżej („Parasole w exe”).

## Karty 12xx: przegląd (2026-10-13 20:30, bez kodu)

- Tom 3 (`z- KATALOG 3 -z.pdf`): objaśnienia 12xx s. 99, spis s. 100, karta na stronę od s. 101 (1201) do s. 178 (1297). Wykonania i pasma A jak w 11xx (wyk. 4 hk 1,30).
- Dziesiątki: 120x przęsło naprężenia; 121x prosta do słupa; 122x prosta od słupa; 123x łuk do słupa; 124x łuk od słupa; 125x rozjazdowe „przechylne” ramiona pojedyncze do słupa; 126x rozjazdowe nieprzechylne pojedyncze od słupa; 127x rozjazdowe „przechylne” podwójne do słupa; 128x rozjazdowe nieprzechylne podwójne od słupa; 129x samo podwieszenie liny nośnej.
- 121x–124x, 126x (oraz 120x, 128x) to mechanika bloku `swing`: ukośnik 6001 (poz. 21) z dolnego izolatora 7100 styczny do ucha 4050 z 4140-2; odciąg to POZIOMA RURA 6002 (poz. 22) z izolatorem 7100 (poz. 38) i końcówką 4400-1 (poz. 15) do uchwytu 4070 (max 0,30 m), bez szekli; wysięg 6011 (poz. 23) wisi hakiem na dolnym 4050; linka 9811-1 (poz. 41, w metrach) z zaciskami 6301 i kauszami 6311 od 4210 do 4140; zaślepki 6531-1 (koniec ukośnika) i 6531-2 (koniec wysięgu). Wystarczy `swing` + dwa `place` zaślepek. Notka w „Uogólnienie solvera” o rurze dolnej od trzeciego mocowania była błędna.
- Zaczepy i mocowania do słupa jak w 11xx (Jan, 20:46): 1,90 / −0,10 m nad przewodem, wyk. 4 1,50 / −0,10 (karta: ~2,00 / ~1,60 m odstępu). Największa różnica względem 11xx: u góry rura 6002 zamiast cięgna 6007.
- 125x/127x: odciąg linowy jak 11xx (4700-1, 7020-1, 6007-3), zamiast 6011 lina 9811-3 (poz. 42) z 5270-3 i 6301-3 od dolnego 4050 do ramion 6203/6205 – nowy klocek.
- 120x i 128x: linka V wzdłuż toru (~0,25 m u góry) – klocek z przesunięciem w X. Ten sam układ jest w kartach 07xx (Jan), więc klocek posłuży obu grupom.
- 129x: bez wysięgu i linki, izolatory ~1,00 m w pionie, 4140 wisi pionowo.
- Długości 6002 z modeli Jana (`end`): -01..-08 0,64 + 0,30·(n−1) m, -09 3,39, -10 3,69, -11 3,09.
- 2026-10-13 21:00: 121x (1210–1217, wyk. 1–5) są w danych (`C12` w `gen_cantilevers.py`), tabele odczytane OCR-em komórek (skrypt poza repo: linie siatki dzielą wiersze i kolumny, tesseract --psm 7 na komórkę, ok. 10 s na kartę). Wzór: ukośnik 6001 jak w 11xx (wyk. 4 o numer niżej), 6002 o numer niżej niż karta (1212 → 6002-03), wysięg 6011 jak w 11xx; 1210 = 6111-01 + 7010 (blok `swing_steady`, zaczepy jak 1110). Ramiona: nazwy 111x-N. 1212 składa się identycznie jak 1112 (7100 + 6002-03 = 7020 + 6007-03 = 1,57 m). Bez ostrzeżeń w zakresie zaczepów −15…+10 cm od dolnej granicy pasma A.
- Karty 12xx podają uchwyt liny 4140-2: to ten sam uchwyt co 4140-01 (inny producent, te same wymiary i zastosowanie – Jan), w danych 4140-01.
- 2026-10-13 21:20: w danych są też 122x, 123x, 124x i 126x (126x tylko wyk. 2–4, tak jest w katalogu); razem 181 schematów 12xx w `C12`. Ramiona: 121x→111x, 122x→112x, 123x→113x, 124x→114x, 126x→112x. 124x wyk. 1 i 5 mają wysięg o numer dłuższy niż 2–4 (z karty). Karty xxx0 i 1231 mają 6111 + 7010 (zaczepy jak 1110).
- Ostrzeżenia w zakresie zaczepów −15…+10 cm od dolnej granicy pasma A: 121x 1/240, 122x 68/240, 123x 31/240, 124x 52/240, 126x 21/126 – jak w 11xx (112x 73/270, 114x 52/240); głównie brak otworu 4400 na skraju pasma i wysięg za krótki do obejmy przy ramionach „od słupa”. Odstaje 1231: 6111-01 za krótki we wszystkich odległościach (zaczepy pożyczone z 1110 – sprawdzić na karcie s. 124).
- 2026-10-13 21:30 (Jan): obejma 4210 może stać 2 cm od końca wysięgu (`rules cord_clamp_inset 0.02`), bo inaczej wystaje poza rurę; katalog nie podaje jej odległości od końca, więc gdy wysięg nie sięga miejsca nominalnego, obejma po prostu staje przy końcu – bez uwagi w logu (wartość `steady.short` w wyniku). 1231: „za krótki” wynikał z położenia obejmy pożyczonego z 113x, a 123x mają inne, dłuższe ramiona (6201-3, 6203-1, 6205-1) – wyjaśni się z modelami ramion.
- Ukośnik za krótki (mniej niż 3 cm rury za uchwytem 4050) w zakresie −15…+10 cm: tylko na skraju +5/+10 cm; zostaje 0,5–2,2 cm rury, najgorzej 1118-4 przy +10 cm (uchwyt 2,5 cm za końcem rury).
- 129x (1290–1297, s. 171–178, jedno wykonanie – w danych „1”): blok `messenger_only` (ukośnik + odciąg sztywny, 4140 leży równolegle do ukośnika – bez linki nic nie odciąga liny w dół, tak jest na kartach (Jan); liczone pętlą `repeat`; bez wysięgu, linki i ramion; pusty zestaw ramion `129x`). Części z tabel: 6001-0n i 6002-0n dla n = 1…8, 4400-01, 4070, 4050, 7100. Pasmo A do osi liny – potwierdzone (Jan). Górny zaczep 0,20 m nad liną (jak 11xx), dolny 1,00 m niżej; wymiary z „~” są płynne, tolerancja ok. 20 cm wystarcza (Jan). Składa się bez ostrzeżeń; ukośnik wystaje 0,25–0,6 m za uchwyt 4050 (może wskazywać, że zaczepy są inaczej).
- 2026-10-13 22:00: nowy klocek `vee <rola> <od> <do> <rozsuw> <oś>` – linka V w 3D (dwie części, druga z rolą `<rola>_2`, rozsunięte wzdłuż toru o ±rozsuw; obrót części liczony w przestrzeni, `place_3d`); wymaga przekompilowania `catenary_cantilever.cpp`. Bloki `swing_vee` i `swing_steady_vee` (generowane z `swing*`, rozsuw 0,125 m – na kartach ~0,25 m).
- 120x (1201–1206, wyk. 1–4; wyk. 2 i 4 to niskie ~1,60 m – inaczej niż reszta 12xx, gdzie niskie jest tylko wyk. 4) i 128x (1280–1286, wyk. 3 i 4) są w danych z linką V. ZAŁOŻENIE: w 120x obejma 4210 w osi przewodu (zestaw `120x`, clamp 0) – do sprawdzenia z modelami ramion. Na rysunkach 120x są dwa uchwyty 4120-3 (poz. 6) na wysięgu – część ramion, na razie nierysowane. W `test_cantilever.cpp` przeliczenie na scenerię sprawdza też 1203 (części obrócone w 3D).
- Karty 07xx (tom 2, s. 28 objaśnienia, s. 30–86 karty; wykonania 2 i 3): 0700–0709 przęsła naprężenia hk 0,45–1,30; 0710–0729 hk 0,25–0,45 (pozioma rura od dolnego mocowania na wysokości przewodu, ukośny odciąg z góry w dół do uchwytu na niej, 4140 pod rurą); 0730–0749 hk 0,45–1,30 (trzy mocowania: odciąg ukośny w dół, rura pozioma, wysięg z własnym izolatorem 39); 0750–0769 hk 1,30–1,80 (jak 12xx, izolatory ~1,50 m); 0770–0799 hk >1,80 (jak 12xx, ~0,90 m, wysięg z izolatorem); 079x przęsła naprężenia. Linka V w 070x, 073x, 079x. Potrzebne klocki: rura pozioma od mocowania i odciąg jako łańcuch do uchwytu na niej; wysokość mocowań liczona od liny nośnej (Jan: wymiary z „~” płynne, ±20 cm).
- 2026-10-13 22:15: 075x–078x w danych (`C07`, tom 2 s. 62–83), wykonania 2 i 3 (części w obu takie same, różnią się ramiona). 075x (do słupa) i 076x (od słupa), hk 1,30–1,80: blok `swing`, nominalna hk 1,40 (jak na rysunku 0752), górny zaczep 0,20 m nad liną, ukośnik −0,10; ukośnik z karty jest o rozmiar krótszy niż w 12xx i przy hk > ok. 1,55 m nie sięga głowicy (przy 1,80 brakuje do 26 cm), a podniesienie dolnego zaczepu kładzie dolny 4050 na izolatorze – Jan (22:24): przyczyną jest regulowany uchwyt ramion 4290 (poz. 12; w tabelach 075x/076x tylko wyk. 3, w wyk. 2 pusto), dzięki któremu rura wysięgu może wisieć wyżej niż 0,22 m nad przewodem, a z nią dolny zaczep ukośnika; Jan wyeksportuje mocowania ramion (albo całe zestawy, na razie bez rozjazdowych). Zrobione 22:40: słowo schematu `tube_steps <podniesienia…>` (nowe pole `cantilever_scheme::tube_steps`, zmiana w `.h`); solver próbuje kolejnych podniesień rury wysięgu (z nią dolny zaczep ukośnika, także na słupie – `mount_strut`) i bierze najniższe bez ostrzeżeń, inaczej to z najmniejszą ich liczbą; wybór w `values["tube.raise"]`. 4290: 7 położeń co 90 mm, 100–640 mm pod osią rury (Jan); 4290-01 przy jednym przewodzie (wyk. 3), 4290-02 przy dwóch (wyk. 2). ZAŁOŻENIE: położenie 100 mm = rura 0,22 m nad przewodem jak w 11xx, każde niższe +0,09 m – sprawdzić z modelem 4290 i ramion. Wynik: 075x bez ostrzeżeń w hk 1,30–1,80 (podniesienie 0–0,27 m), 076x tylko brak otworu 4400 na skraju pasma; nominalna hk 075x/076x z powrotem 1,55. 077x/078x, hk > 1,80: `swing_steady` (6111 + 7010), nominalna hk 2,30, ukośnik 0,90 m pod górnym zaczepem, wysięg 0,22; bez ostrzeżeń w hk 2,05–2,55 (078x tylko brak otworu 4400 na skraju pasma).
- 2026-10-13 22:55: 075x–078x przerobione na wysokości ze złożeń Jana z Blendera (`zlozenia.json` zawiera też 070x–079x!): hk, zaczepy 7100/7010 i położenie obejmy 4210 z wyk. 3 (osobny zestaw ramion na kartę, `registration 0751` itd.). Uchwyt 4290: rura 0,2325 m nad przewodem w położeniu najwyższym (złożenia 077x: 0,233), 075x/076x w złożeniach dwa skoki niżej (0,412). Nowe słowo schematu `tube_prefer` (pole w `.h`): solver próbuje podniesień od najbliższego preferowanemu; zaczepy w schemacie odpowiadają podniesieniu preferowanemu, a dolny zaczep ukośnika przesuwa się o różnicę. Zgodność ze złożeniami (44): rura do 3 mm, dolny 4050 do 2,5 cm, uchwyt główny do 1,2 cm (do słupa) i ok. 7 cm (od słupa, jak 11xx – 4140 w Blenderze pionowo).
- Wspornik lekkich ramion 4240 (Jan): regulacja PŁYNNA 115–270 mm od osi rury (-1, -2), 115–380 mm (-3, -4); położenia typowego nie ma, środek lepszy niż skrajność. Dane: wyk. 1 i 5 w 11xx i 121x–124x mają `tube_steps` −0,107…+0,048 co 1 cm i `tube_prefer 0`: złożenia z Blendera stoją na 222 mm (krótszy -1/-2; dłuższy -3/-4: 272 mm – Jan, 23:47). Do eksportu modeli Jan ustawia ruchomy element na równe 200 mm (położenie w modelu nie ma znaczenia, exe ustawia go sam).
- Eksport wsporników 2026-10-14 00:20 (folder `components`, sprawdzony): 4240 składa się z dwóch plików – zwis `4240-02` (krótki, `slide_min` 97,1 mm, `slide_max` 252,1 mm w −Z) albo `4240-04` (długi, 97,1 / 362,1 mm) i głowica `4240-21` (pod jedną łapkę, `eye` 50 mm w −Y) albo `4240-22` (pod dwie łapki, `eye` 45 mm w −Y). Katalogowe: 4240-01 = 02 + 22, 4240-02 = 02 + 21, 4240-03 = 04 + 22, 4240-04 = 04 + 21. Głowice 4290: `4290-21`, `4290-22` (`eye` 69,9 mm w −Y); korpusu 4290 z `hole_1…7` jeszcze nie ma. `4280-01…04` (pierwotnie wyeksportowane z literówką jako 4980; Jan już przemianował pliki, 4980 nie ma), `4990-01…06` – inna odmiana uchwytów ramion odciągowych (`eye` 196 / 274 mm w −Z). Otwory 4290: `hole_1` najbliżej rury (najwyżej), dalej w dół – jak `pin_1…5` w 4400 liczone od zera. Położenie zwisu w złożeniach z Blendera: 222 mm od osi rury (krótki), 272 mm (długi) – tak jest w danych (`tube_prefer 0`).
- Eksport 2026-10-14 00:45: korpusy 4290 `4290-02`, `-04`, `-06` (fazy _LOD0…3), puste `hole_1…7` od 93,4 do 633,4 mm w −Z co 90 mm od zera (spód rury); `4260-01/-02` (`eye` 189,8 mm w −Z), `4280-01…04` (`eye` 196 mm w −Z). Składanie 4290 jak 4240: korpus parzysty (-02 dla 01/02, -04 dla 03/04, -06 dla 05/06) + głowica; w 4290 NIEPARZYSTE wykonania = jedna łapka (`4290-21`), PARZYSTE = dwie (`4290-22`); w 4240 odwrotnie (01/03 = dwie łapki, `-22`; 02/04 = jedna, `-21`). Zgodne z tabelami: 075x wyk. 3 (jeden przewód) 4290-01, wyk. 2 (dwa) 4290-02; 11xx wyk. 1 (dwa) 4240-01, wyk. 5 (jeden) 4240-02.
- `hole_1` wypada 93,4 mm od spodu rury, czyli 112,4 mm od osi, a Jan podawał 100 mm (najdalszy 640 mm „pod rurą 38”, w modelu 652,4 od osi / 633,4 od spodu). Rozstrzygnięte (Jan, 00:51): na rysunku przy 640 mm jest „~”, różnica w granicy błędu – obowiązują punkty z modelu.
- `4270-01/-02` (eksport 00:50): uchwyt ramion zaciskany na linie odciągowej, zero w osi liny, `eye` 32,8 mm w −Z, fazy _LOD0…3. Gdzie występuje – jeszcze nie wiadomo (Jan, 00:56); w 125x/127x go nie ma: na linie 9811-3 siedzą tam poz. 17 „5270-3” (6/4/4 szt.) i poz. 30 6301-3 – osobna konstrukcja, do rozpracowania przy składaniu 125x/127x.
- `4250-01…04` (eksport 01:00): wsporniki ciężkich ramion (11xx/12xx wyk. 2–4; w tabelach 4250-3, 4250-4), bez regulacji, zero na spodzie rury, `eye` 30 mm w −Z, fazy _LOD0…3. Komplet uchwytów ramion na dysku: 4240 (zwisy -02/-04 + głowice -21/-22), 4250-01…04, 4260-01/-02, 4270-01/-02, 4280-01…04, 4290 (korpusy -02/-04/-06 + głowice -21/-22), 4990-01…06.
- Zestawy ramion (Jan, 01:17): pliki `11xx-0N` (N = wykonanie wysięgnika), zero w punkcie mocowania do uchwytu, pusty `wire` w osi przewodu jezdnego. Dla 12xx wykonania mogą się nie pokrywać z tym, co faktycznie montowano – sprawdzić na tabelach (poz. 5, 12, 25, 26). Uchwyty z obejmą 110 mm nad zerem (4280-01/-02, 4290-04, 4990-03/-04) są na teownik. Kierunek 4250/4270 (bryła w +Y): Jan sądzi, że dobrze; potwierdzi na konkretnym wysięgniku z 4250/4270.
- Zestawy ramion na dysku (01:20): `11xx-01`, `-02`, `-03`, `-05` (wyk. 4 = jak 3: te same ramiona 6202-1 i uchwyt 4250-3). Stan: zero modelu w osi przewodu (pusty `wire` w (0,0,0)), siatka przesunięta do punktu zawieszenia (11xx-01: Y 1,158, Z 0,011), bez faz LOD (jedna siatka `11xx-0N`, ok. 5,9 tys. wierzchołków w -01). Ustalone: zostaje zero w osi przewodu (wygodniejsze – zestaw stawiany wprost w punkcie przewodu); Jan doda pusty `mount` w punkcie zawieszenia na uchwycie i fazy `_LOD` (zapowiedział na 2026-10-14). Stary model 4240 w złożeniach z Blendera liczył położenie od innego punktu niż nowy (Jan), więc różnica 0,90 / 1,16 m nie jest błędem.
- Zestawy ramion 2026-10-14 21:00: punkty `wire` (0,0,0) i `holder` (punkt zawieszenia na uchwycie; nazwa `holder`, nie `mount`) oraz fazy _LOD0…3 są. 11xx-01 (4240-01) i 11xx-05 (4240-02) zgodne ze złożeniami co do mm (rura 0,220 / 0,224 przy zwisie 222 mm). 11xx-02 i -03 do przerobienia przez Jana: mają nie te łapki – przy 4250 (ucho 39 lub 48 mm od osi rury) muszą być ramiona z tabel: wyk. 2 – 6204-1 + 6204-2 (poz. 25/26), 4110-1 ×2 (poz. 5), uchwyt 4250-4; wyk. 3 i 4 – 6202-1 (poz. 25), 4110-1 ×1, uchwyt 4250-3. Dla porównania wyk. 1 – 6201-1 + 6201-2, 4130-1 ×2, 4240-1; wyk. 5 – 6201-1, 4130-1 ×1, 4240-2 (karta 1112/1212). Łuk (113x/114x, złożenia z Blendera): wyk. 1 – 6201-03 + 6201-04, 4130 ×2, 4240-01; wyk. 2 – 6205-01 + 6205-02, 4110 ×2, 4260-02; wyk. 3 i 4 – 6203-01, 4110, 4260-01; wyk. 5 – 6201-03, 4130, 4240-02. Proste 111x = 112x, łuk 113x = 114x, więc potrzebne dwa komplety zestawów: `11xx-0N` (prosta) i osobny łukowy (propozycja nazw `113x-0N`). Ustalone 21:10 (Jan): zestawy ramion robione NA GOTOWO jako jeden model (ramiona + uchwyty przewodu 4130/4110 w stałym kącie; składanie z osobnych części dawałoby 2–6 submodeli zamiast jednego). Osobno zostają tylko wsporniki na rurze (4240/4250/4260/4290), bo są regulowane i zależą od rury. Komplet dla 11xx/12xx: prosta 01–05 (`11xx-0N`, wyk. 4 = 03) i łuk 01–05 (wyk. 4 = 03); „od słupa” to ten sam zestaw obrócony przez exe o 180° wokół pionu. Ramiona rozjazdowe (z tabel): 126x wyk. 2 – 6209-1 + 6209-2, 4110 ×2, 4260-2; wyk. 3 i 4 – 6206-1, 4110, 4260-1; 128x wyk. 3 i 4 – 6206-1 ×2, 4260-2. 6207 i 6208 w odczytanych tabelach nie występują – pewnie 125x/127x albo 070x–074x (tych tabel jeszcze nie czytano).
- Zestawy ramion 2026-10-14 21:30 – pliki `11xx-0N` zastąpione nazwami po ramionach (Jan): `6201-01` i `6201-02` (POPRAWKA 21:33, Jan: to długie ramiona 6201-03/-04, czyli ŁUK – pojedyncze wyk. 5 i para wyk. 1, oba na 4240; Jan przemianowuje; ustalone nazwy plików 6201: `-01` jeden drut krótkie (prosta wyk. 5), `-02` dwa druty krótkie (prosta wyk. 1), `-03` jeden drut długie (łuk wyk. 5), `-04` dwa druty długie (łuk wyk. 1)), `6202-01` (prosta wyk. 3/4, 4250-03), `6204-02` (prosta wyk. 2, 4250-04), `6203-01` (łuk wyk. 3/4, 4260-01), `6205-02` (łuk wyk. 2, 4260-02). Każdy ma `wire` (0,0,0), `holder`, fazy _LOD0…3. Sprawdzone ze złożeniami z Blendera (rura 0,220–0,228): 6201-01/-02 z 4240 na 222 mm – co do mm; 6202-01, 6204-02 z 4250 (ucho 30 mm pod spodem rury) – 0,228 / 0,2284; 6203-01, 6205-02 z 4260 (ucho 189,8 mm pod spodem) – 0,2307 (2,7 mm wyżej niż w złożeniach), położenia w Y równe złożeniom. Brakuje prostej wyk. 1 i 5 (krótkie 6201-01/-02).
- Konwencja modeli części regulowanych (ustalona 2026-10-13 22:45, Jan eksportuje): wszystko, co się przesuwa, osobnym plikiem. ZMIANA 23:00: zero wsporników ramion (4240, 4290, przyszłe na teownik) w najniższym punkcie styku z rurą/półką teownika, w osi wspornika (rura/teownik wzdłuż Y, wspornik w −Z); exe dodaje promień rury (6011, 6111: Ø38, czyli 0,019 m – Jan; trzeba dopisać pole promienia rury w danych, gdy wsporniki wejdą do solvera). Puste mierzone od tego zera, więc o 19 mm mniej niż na karcie. 4240: korpus `4240-0N` z pustymi `slide_min` (96 mm) i `slide_max` (251/361 mm); ruchomy element osobno (`4240-0Ns`, zero w punkcie zawieszenia ramion, przesuw wzdłuż Z). 4290: `4290-0N`, puste `hole_1`…`hole_7` (81…621 mm od zera, od rury). Zestawy ramion bez wsporników, zero w punkcie zawieszenia na wsporniku, pusty `wire` w osi przewodu jezdnego. Ostrzeżenia w zakresie −15…+10 cm spadły: 112x 73→45, 114x 52→40, 123x 31→1 (1231 też się składa), 111x 7→5; reszta to brak otworu 4400 na skraju pasma przy „od słupa”. Porównanie 11xx ze złożeniami bez zmian (pierwsza próba to podniesienie 0).
- Jeszcze nie: 1267–1269 i 1287–1289 (głowica 4500, wysięg z rury 6001), 125x, 127x, 070x–074x (niskie hk: pozioma rura od mocowania, ukośny odciąg w dół), 079x (same przewody w przęśle naprężenia, bez liny nośnej).
- Tabele części: OCR wiersz po wierszu daje czyste numery katalogowe, komórki wykonań zaszumione; OCR komórek trwa >10 min na 78 kart – robić partiami albo czytać ręcznie.
- `4490-00` to część niekatalogowa, która zastępuje linkę 9811 (Jan, 20:46): w 12xx rola `cord` = 4490-00, osobnego modelu 9811 nie będzie. Zaślepek 6531 nie będzie jako osobnych części (Jan: ewentualnie w modelu rury), więc w 12xx się ich nie stawia. Ramiona odciągowe (11xx i 12xx) – później, osobny duży temat.

## Słup 1701 (dane od Jana i z modelu, 2026-10-11)

- Model: `models/siec_trakcyjna/slupy/1701.t3d` (jedna siatka, bez LOD-ów i punktów; razem z fundamentem do −2,93 m). Zero modelu na główce szyny w osi słupa.
- Słup betonowy: góra na 7,46 m nad główką szyny, długość 8,75 m (dół na −1,29 m, zatopiony w fundamencie).
- UWAGA, poprawione 23:20: w stronę toru zwrócona jest ściana o szerokości ok. 20 cm (19,8 cm; głowica i stopa 21 cm), a wymiar ZBIEŻNY biegnie od toru w głąb (w modelu oś Y): 17,5 cm u góry, 38,5 cm u dołu, 2,4 cm na metr, liczony od góry na całej długości. Czoło słupa jest więc w połowie tego wymiaru od osi: ok. 8,9 cm na 7,30 m, ok. 11 cm na 5,50 m. Wysięg zależy od wysokości zaczepu.
- Stały jest rozstaw śrub mocowań (biegną po bokach słupa, po obu stronach ściany 20 cm), zmienia się ich długość (głębokość słupa na wysokości mocowania).
- Górne mocowanie dla sieci 5,60 m / hk 1,70 m ląduje na 7,30 m (16 cm pod górą słupa), nie na 7,50 m jak w kartach 111x (1,90 m nad przewodem). Jan: słup mógł nie być projektowany pod wysięgniki rurowe; jeśli coś nie wychodzi, ignorować.
- Sprawdzone solverem: karty 1111–1114 wyk. 1 z zaczepem odciągu na 1,70 m zamiast 1,90 m składają się z tych samych części, ten sam otwór końcówki 4400, odstęp uchwytów różni się o najwyżej 2 cm. Wysokość zaczepu jest daną wejściową, więc wystarczy ją brać ze słupa.
- Słupy palowe mają zwykle podstawę na poziomie główki szyny; są też warianty peronowy i szlakowy, odpowiednio wyżej i niżej (ile, jeszcze nie podane).
- Niewyjaśnione: głębokość mocowania (czoło słupa -> zaczep izolatora), różnice wysokości wariantów.

## Mocowania do słupów (karty tomu 5, strony 40–46; przeczytane 2026-10-11)

- `4610` wspornik ukośnika jednostronny (karta 40-4610): od czoła słupa 145 mm do pionowej osi obrotu, dalej 80 mm do sworznia ø16 izolatora, czyli zaczep izolatora ukośnika 225 mm od czoła; sworzeń 15 mm pod osią śruby mocującej.
- `4620` uchwyt izolatora odciągu jednostronny (karta 30-4620): ucho ø16 na pręcie gwintowanym, 180–230 mm od czoła słupa (regulowane).
- `4630` uchwyt słupowy izolatora jednostronny (karta 40-4630): sworzeń ø16 ok. 95 mm od czoła, 13 mm nad osią śruby.
- Wykonania we wszystkich trzech różnią się tylko sposobem przykręcenia: 1, 2 – śruba hakowa M16×130; 4 – z dociskiem do kątownika (M16×60); 5, 7, 8, 10 – śruba przelotowa z podkładką M16×170/240/280; 6 – śruba M16×60. Długości są skokowe, z tabeli.
- Dwustronne (parasole, jeden słup i dwa wysięgniki): `4640` wsporniki ukośników, `4650` uchwyty izolatora odciągu, `4660` uchwyty słupowe izolatora, `4670` wspornik ukośników z uchwytami odciągu. Karty jeszcze nie rozpisane na punkty.
- Ustalenie z Janem (23:23): mocowanie dla słupa betonowego to trzy osobne pliki t3d: przód (wspornik/uchwyt z łbami śrub), pręty (same trzony śrub, skalowane przez exe na głębokość słupa) i tył (płaskownik z nakrętkami i podkładkami). Skalowany jest tylko plik prętów; exe skaluje wyłącznie całe egzemplarze modeli, więc nie submodel.
- Wykonanie 3 (śruby po zewnątrz słupa betonowego) jest tylko w starym katalogu: `E:\SYF\INNE\PDF\Katalog ESN\kolprojekt3.pdf`, strony 45–51 (karty 25-4610, 25-4620, 35-4630, 24-4640, 24-4650, 34-4660, 24-4670). 4610 wyk. 3: wspornik 4614-2, 2 śruby M16×300 (poz. 7), 1 płaskownik 4635-1 z tyłu. Stara karta 4610 podaje 130 mm do osi obrotu, 210 mm do sworznia i 45 mm (nowa: 145, 225, 15) – do ustalenia z Janem, wg której modeluje. 4630 wyk. 3: M16×280, sworzeń 93 mm od czoła.
- Do jakich konstrukcji są wykonania ZESPOŁÓW zamocowań (to numery wykonań kart 05xx, NIE części 4610/4620/4630) (objaśnienia działu 0500–0539 w tomie 1 nowego katalogu): 1 – słupy indywidualne z ceowników 120, 140, 160; 2 – z ceowników 180, 200; 4 – słupy bramek i słupy przestrzenne o rozstawie 400×600; 5 – wsporniki bramek lub wysięgników przez dwa tory; 7 – słupy z dwuteownika 180, 200 na fundamentach palowych; 8 – z dwuteownika 220, 240 na palowych; 10 – z ceowników 120–160 na palowych; 11 – z ceowników 180, 200 na palowych; 17 – konsole do rozstawionych wysięgników. Wykonania 3 (słup betonowy) nowy katalog nie ma. Zespoły zamocowań: karty 0501–0505, 0511, 0512, 0517–0519, 0522, 0533.
- Przełożenie wykonania zespołu na części (karta 53-0501, zamocowania jednostronne wysięgnika przechylnego: 1 × 4610 + 1 × 4620): zespół 1 -> części -1; 2 -> -2; 4 -> -4; 5 -> -5; 7 -> -7; 8 -> -8; 10 -> -10; 11 -> -8 (to samo co zespół 8). Dopiski na karcie: wyk. 10 na słupy 1611 z C 120–140, wyk. 11 na C 160–200; słupy 1611-17 i 1617-7 wymagają większego rozstawu otworów (stosować 0501-2). Części w wykonaniu 11 ani 17 nie istnieją. Części -6 (krótka śruba M16×60) są tylko w zamocowaniach rozstawionych wysięgników (karta 13-0517): 4610-6 + 4620-6 na konsolach 4890-1 (zespół 1), 4890-2 (zespoły 7 i 10), 4890-3 (zespół 17).
- Ustalone z Janem (23:35): wymiary 4610 wg NOWEJ karty (145 mm do osi obrotu). Mocowania sztywne (wyk. 1, 2 ze śrubami hakowymi, 4, 6) idą jako jeden plik bez tyłu i bez skalowania; przelotowe wokół słupa (3, 5, 7, 8, 10) jako przód + pręt skalowany + tył. W przodzie puste punkty `rod_1`, `rod_2` (osie śrub na czole słupa), `eye`, w 4610 także `axis`. Bez odpowiedzi: gwint wystający za nakrętką, głowica 4610 osobno czy na stałe.
- Ustalone z Janem (23:45), ZASTĘPUJE podział z 23:23 i 23:35: mocowania idą jako gotowce ze śrubami, nic nie jest skalowane (bez pliku pręta i punktów `rod_*`). Słupy z ceowników (wyk. 1, 2, 10, 11) też zwężają się ku górze, tak jak beton. Wyk. 1 i 2 (śruby hakowe): jeden plik, exe tylko dosuwa mocowanie do czoła słupa na danej wysokości. Zespoły 3 (beton), 10 i 11 (ceowniki na palach; części -10 i -8) zaciskają się wokół słupa: przód ze śrubami w pełnej katalogowej długości + OSOBNY plik tyłu (płaskownik z nakrętkami), nasuwany przez exe na głębokość słupa na wysokości mocowania; gwint wystaje za nakrętkę. Pozostałe (części -4, -5, -6, -7 oraz -8 na dwuteowniku: stały przekrój) w całości jako jeden plik. Zero przodu na czole słupa w połowie między śrubami, zero tyłu na tylnej ścianie słupa; punkty `eye`, w 4610 także `axis`. Rejestr konstrukcji musi podawać głębokość słupa na dowolnej wysokości (zbieżność jak w 1701) dla każdego typu słupa – wymiary od Jana. Uwaga: część -8 służy i dwuteownikom 220–240 (zespół 8, stały przekrój), i ceownikom 160–200 na palach (zespół 11, zbieżne), więc tył -8 musi być osobnym plikiem.
- Ustalone z Janem po północy (2026-10-12), konwencje modeli mocowań:
  - 4610 przód: zero na płaszczyźnie przylegania do słupa, w połowie między śrubami, na wysokości ich osi; słup w +Y, wspornik w −Y; punkty `axis` (pionowa oś obrotu, 145 mm) i `eye` (sworzeń izolatora, 225 mm, 15 mm pod osią śrub), luzem obok faz LOD. Plik tyłu: zero na płaszczyźnie przylegania do tylnej ściany słupa, bez punktów. Czy głowica 4610 będzie osobnym plikiem (obracanie za wysięgnikiem), Jan jeszcze nie zdecydował; obracanie byłoby liczone raz przy wczytaniu, nie na żywo.
  - 4620: uchwyt z nakrętkami bez pręta (`4620-NN.t3d`, punkt `eye` przy wysuwie 180 mm wyznacza oś) + OSOBNY plik pręta z uchem, zero w osi ucha ø16, pręt biegnie w +Y; exe ustawia wysuw 180–230 mm od czoła słupa.
  - „Rozstawione wysięgniki” (karty 0517–0519) to dwa wysięgniki na jednym słupie po tej samej stronie; nie mają związku z sekcjonowaniem ani przęsłami naprężenia. Części w wykonaniu 6 występują tylko tam: 13-0517 (4610-6, 4620-6 na konsolach 4890-1/-2/-3), 13-0518 (4610-6 na 4890), 33-0519 (4630-6 na konstrukcjach 4690-1/-2/-4/-5; 4690 to pozioma belka pod uchwyty wysięgów pomocniczych). Sprawdzone OCR-em w tomach 1–3 i na 23 ze 106 stron tomu 4.
  - Nazwy plików katalogowe: `4610-06`, `4620-06`, `4630-06`, `4890-01..03`. W konsoli 4890 zero na płaszczyźnie przylegania do słupa i punkty `mount_1` (po stronie X+) i `mount_2` (X−) na płaszczyźnie styku z mocowaniami; w mocowaniach -06 zero na płaszczyźnie styku z konsolą. Jan ma 4890 prawie gotowe. Niewyjaśnione: zespół 0517 ma dwie konsole 4890 na jeden 4610-6 i jeden 4620-6 – jak dokładnie się to dzieli między dwa wysięgniki.
  - Pliki tyłu (płaskowniki z nakrętkami) dla 4610, nazwy nadane przez Jana (to nie numery katalogowe wykonań): `4610-20` do 4610-03 i 4610-05, `4610-21` do 4610-07 i 4610-08, `4610-22` do 4610-10. Śruby zostają w siatce przodu w pełnej katalogowej długości, bez punktów; tył ma tylko pivot na płaszczyźnie przylegania, w połowie między otworami, nakrętki przelotowe. Odległość tyłu = głębokość słupa na wysokości mocowania z rejestru konstrukcji. Punkty `rod_1`/`rod_2` nieaktualne. Te same trzy pliki tyłu służą analogicznie 4620 i 4630 (-20 do wykonań 03/05, -21 do 07/08, -22 do 10).
  - Eksport testowy 4610 obejrzany 2026-10-12 01:10 (bez LOD-ów): głowica jest OSOBNYM plikiem `4610-00` (zawias), pivot w pionowej osi obrotu, punkt `eye` (0; −0,0798; +0,0344). Wsporniki `4610-01, -02, -03, -04, -05, -06, -07, -08, -10` mają punkt `axis` (0; −0,1487; +0,0243), w -04 Y = −0,1587; zaczep izolatora wypada więc 228,5 mm od czoła słupa i 58,7 mm nad zerem wspornika (karta: 145 + 80 = 225 mm). Śruby w przodzie: -03 do +0,295, -05 do +0,170, -07 do +0,230, -08 i -10 do +0,270, haki -01/-02 do +0,119. Tyły `4610-20/-21/-22`: Y 0…0,030, zero na płaszczyźnie przylegania. Zabłąkane submodele `4620-S5` w -07/-08 usunięte (eksport 01:25); `4610-20` niesymetryczny w X celowo (Jan).
  - Mocowania dwustronne (4640 i pokrewne, ustalone 2026-10-12 23:34): połówka po drugiej stronie słupa to ten sam model obrócony przez exe o 180° wokół pionu i dosunięty o głębokość słupa; modeli odbitych ani obróconych Jan nie robi. Połówki różnią się tylko tym, że jedna ma śruby, a druga podkładki z nakrętkami. Przykład od Jana: 4640-05 = po jednej stronie `4610-05` (ze śrubami), po drugiej `4640-05` (z nakrętkami), oba w standardowym ułożeniu (zero na płaszczyźnie przylegania, słup w +Y). Potwierdzone (23:36): tak samo w 4650, 4660 i 4670 – strona ze śrubami to jednostronny odpowiednik o tym samym numerze wykonania (4610/4620/4630-NN), druga strona to 46x0-NN z nakrętkami. Strona z nakrętkami 46x0-05 pasuje też do wykonań 07 i 08; osobna jest tylko 46x0-10 (węższy słup). Wyjątek 4670 (mieszaniec; POPRAWIONE przez Jana 2026-10-17, wcześniej błędnie 4660): ukośnik jednego wysięgnika i odciąg drugiego na wspólnej wysokości; strona ze śrubami to 4610-NN (ukośnik), strona z nakrętkami to 4650-NN (odciąg), wg tej samej zasady 05 dla 05/07/08 i osobno 10. Osobnego modelu 4670 nie ma.
  - Eksport z LOD-ami sprawdzony 2026-10-13 00:10, wszystko w porządku: 4610-00…10, 4610-20/21/22, 4620-00…10, 4630-01…10, 4640/4650/4660-05 i -10; fazy _LOD0…_LOD2 na najwyższym poziomie, punkty luzem. Punkty: 4610 `axis` 148,7 mm od czoła (-04: 158,7, bo kątownik), zawias 4610-00 `eye` 79,8 mm od osi obrotu; 4620/4650 `eye` 180 mm od czoła we WSZYSTKICH wykonaniach (Jan: wysuw liczony zawsze do tego samego miejsca, stary katalog liczy do końca kątownika, stąd jego 190); pręt 4620-00 z zerem w osi ucha, 145 mm w +Y; 4630/4660 `eye` 97 mm od czoła, 39,5 mm nad zerem (-04: 107 mm).
- To zamyka pytanie o głębokość mocowania: ukośnik 0,225 m, odciąg 0,18–0,23 m, wysięg pomocniczy z izolatorem ok. 0,095 m od czoła słupa.

- Ramiona w solverze (2026-10-14 22:00): krok `hangarms ?arms arms_bracket ?arms_head steady registration` w składankach `swing`/`swing_steady` (i pochodnych `_vee`), przed `registration`. Zestaw stawiany zerem w punkcie przewodu; „od słupa” (punkt strony z y < 0) obrót o 180° wokół pionu. Wspornik: y = punkt `holder` zestawu − ucho głowicy/wspornika, zero = oś rury odciągu w tym y minus promień 0,019. 4240: przesuw (zwis) liczony z `holder.z` i ucha głowicy, ostrzeżenie poza `slide_min`…`slide_max` (−0,0971…−0,2521 / −0,3621); 4250/4260 stałe – ostrzeżenie, gdy ucho odstaje > 1 cm. Ostrzeżenie też, gdy wspornik wypada poza długość rury odciągu. Wartość `arms.slide`. Przydział (`arms_for` w generatorze): prosta 111x/112x/121x/122x – wyk. 1: 6201-02 + 4240-02 + 4240-22; 2: 6204-02 + 4250-04; 3/4: 6202-01 + 4250-03; 5: 6201-01 + 4240-02 + 4240-21; łuk 113x/114x/123x/124x – 1: 6201-04 + 4240-02 + 4240-22; 2: 6205-02 + 4260-02; 3/4: 6203-01 + 4260-01; 5: 6201-03 + 4240-02 + 4240-21. Ramiona ma 323 schematy (11xx, 12xx z kart, 120x/128x). Ostrzeżenia ramion nie biorą udziału w wyborze wysokości rury (podnoszenie ich nie usuwa). Przy wysięgu nominalnym i wyżej jedyne ostrzeżenia ramion to 123x wyk. 1/5 i części 114x/124x przy przesuniętej linie (wspornik wypada poza krótką rurę 6111) – do oceny w symulatorze. 1112-1: wspornik y 0,904 (złożenie 0,9025). Testy: wysięgnik na słupie 23 części (13 + 3 ramion + 7), z punktów 2 × 16. Rozjazdowe (6206/6209, 126x/128x) – jeszcze nie.

- **Sceneria katalogu** (2026-10-14 22:15): `td_katalog.scn` + `td_katalog.scm` (generuje `gen_tk.py`, klucz `td_katalog_klucz.csv`): td.scn bez zmian (stare sb165 zostają) + pole obok toru – wszystkie 434 schematy raz, na słupach 1701, rząd na grupę kart (16 rzędów, x = −30 … −150 co 8 m, pierwszy rząd 75x), w rzędzie co 3,5 m od z = 150. Wysięg w środku pasma A, lina pionowo nad przewodem na hk schematu, przewód 5,8 / główka szyny 0,2. Kolumna ostrzeżeń w kluczu z solvera na słupie (`gen_tk.py <plik>`): prawie wszędzie „mocowanie odciągu obniżone do 7,30 m” (znane, słup 1701), poza tym jedno ostrzeżenie ramion.

- 2026-10-14 22:20: 129x – uchwyt 4140 przechylony hakiem do słupa, 60° od pionu (Jan: ok. 120° od ułożenia wzdłuż ukośnika); głowica 4050 przesuwa się po rurze ok. 13 cm do słupa. 07xx dostały ramiona (tabele tomu 2): wyk. 2 – 6205-02, wyk. 3 – 6203-01; 075x/076x na 4290 (korpus 4290-02, bo rura 6011 ma 38 mm (Jan: -02 na rurę 38 mm, -04 na teownik, -06 na rurę 60 mm); głowica -22 / -21, ucho −0,0699 w Y), 077x/078x na 4260-02 / -01. 4290 w solverze: punkty `hole_1`…`hole_7` z modelu, głowica w otworze najbliższym punktowi zawieszenia, ostrzeżenie > 1 cm; wysokość rury dobierana tak, by otwór pasował (`arms.hole`). Z wyboru wysokości rury wyłączone jest już tylko ostrzeżenie „wspornik poza rurą”. Brak modelu `6111-08` (0783/0784, wyk. 2 i 3) – do zrobienia przez Jana.

- **Parasole w exe** (2026-10-14 22:40): w scenerii jawne słowo `umbrella <nazwa>` w dwóch wpisach ze słupem (Jan: rozpoznanie jawne, nie po położeniu); słup tego samego typu w tym samym punkcie (do 5 cm), inaczej błąd i składanie osobno; tak samo, gdy nazwa ma inną liczbę wpisów niż 2. Oba wysięgniki składane najpierw osobno (wysokości mocowań w `values` jako `mount.stay/strut/steady`, od główki szyny), potem razem: dla każdego mocowania, które ma połówkę z nakrętkami (`twin` w danych mocowania: 46x0-03/05/07/08 → 4640/4650/4660-05, -10 → -10; Jan: dla 03 też -05), a obie wysokości różnią się najwyżej o `rules umbrella_spread` (0,10 m), wspólna wysokość = średnia (Jan); pierwszy wpis stawia słup i stronę ze śrubami (4610/4620/4630-NN), drugi połówki z nakrętkami, obie bez tyłów. Mocowanie bez `twin` (01, 02, 04, 06) albo z większą różnicą – osobne mocowania jednostronne na własnych wysokościach (Jan: bywa wspólne tylko dolne, górne osobno). 4670 (mieszaniec) jeszcze nie. API: `cantilever_umbrella`, przeciążenie `solve_cantilever_on_pole(..., Umbrella, Result)`, `umbrella_mounts()`. Test w `test_scene.cpp` (parasol 1112-1 × 2 = 21 + 20 części). W `td_katalog` ostatni rząd (x = −162) to 10 parasoli, w kluczu „parasol uN”, strona ±X; przy 1701 odciągi i tak wszędzie lądują na 7,30 m, osobne wychodzą ukośniki 1292/1112 i 0772/1112 oraz odciągi 1116-1/1126-4.

- **07xx niskie** (2026-10-14 23:30; karty tomu 2 s. 30–61 i 84–89, tabele z OCR, rysunki obejrzane; wysokości izolatorów i hk ze złożeń z Blendera – Jan: rury w złożeniach są pospawane z izolatorami, więc tylko izolatory są wiarygodne): 90 schematów, wszystkie składają się na 1701.
  - 070x (wyk. 2, 3; hk 0,55) `top_head_contact`: górna pozioma 6003-(3..8) z 4050 + 4140 i głowicą 4500-02 na końcu (4050 najwyżej 0,30 m od końca), odciąg 6002 do 4500 przez 4400; wysięg 6111 na 7010 na wysokości drutu z uchwytami 4120-03 wprost na rurze (wyk. 2 dwa co 0,08 m, wyk. 3 jeden) – „zerowe”; linka V. 073x/074x (wyk. 1, 2, 3; hk 0,60) `top_head_in/out`: to samo, na wysięgu 6111 ramiona (wyk. 1 6201-02 + 4240-02 + 4240-22, 2 – 6205-02 + 4260-02, 3 – 6203-01 + 4260-01), 073x do słupa, 074x od słupa.
  - 071x/072x (wyk. 2, 3; hk 0,35) `level_arms_in/out`: jedna pozioma rura (071x 6002-(3..8), 072x 6001-(3,5..9)) z 4050 + 4140, odciąg 6002 do 4070 + 4400; ramiona 6205-02/6203-01 na 4290 (głowica -22/-21) na tej rurze. 071x: 4070 najwyżej 0,30 m przed 4050; 072x: 4070 najwyżej 0,30 m przed wspornikiem 4290 (Blender: 4070 ok. 0,7 m za 4050).
  - 079x (wyk. 1, 3; bez liny nośnej) `level_contact`: pozioma 6002-(3..8) na wysokości drutu z uchwytami 4120-04 wprost na rurze (2 / 1), odciąg do 4070 + 4400 (0,10–0,30 m przed drutem). Wysokości wszystkich z 0790 (inne 079x nie mają złożeń).
  - Nowe w solverze: krok `anchor <punkt> <cel> <długość> <część z otworami>` – zaczep odciągu przesuwany w pionie, aż odciąg z najbliższym otworem 4400 sięgnie głowicy 4500 (karta: „~1,20 m”); na słupie mocowanie odciągu idzie za nim (drugi przebieg). Wyrażenia `<rola>.<punkt>.y/z` (nazwane punkty modelu części).
  - Modele od Jana (w drodze): 4120-03/-04 (zero w osi drutu, `eye` w osi rury – Jan 22:56), 4500-02 (zero w osi rury na jej końcu, `eye` sworzeń 4400), 6003-03…08 i -10, 6111-08. PUNKTY TYMCZASOWE w danych: 4120 `eye` 0,0538 / 0,0629 nad drutem, 4500 `eye` (0; 0,06), długości 6003 ze złożeń (od zera rury do zera 4500, minus 0,036). Korpus 4290 w 071x/072x tymczasowo -02 – czeka na średnicę 6002/6001 (pytanie do Jana); przy 38 mm otwór chybia o 1,4 cm.
  - 0748: wysięg 6111-14 = niekatalogowa, przedłużona 6111-08, L = 4,875 m (Jan 23:16; model jest). 4120-01…04 i 4500-01/-02: punkty `eye` z modeli Jana (4120: 0,044 / 0,0504 / 0,0519 / 0,0629 nad drutem; 4500: 0,063 nad osią rury), rura w 4500 wchodzi po Y (Jan).
  - 6003-01…10 (modele Jana 23:29): zero w otworze na izolator, `end` = otwór montażowy 3 cm przed końcem rury (−0,64 … −2,74, -09 −3,39, -10 −3,69, jak 6002), `eye` 0,05 m od zera (nie wiadomo, co tam idzie). W danych length = end + 0,03 (do końca rury, tam 4500), pin 0,03. Po tym w 0738/0748 odciąg 6002-09 dalej nie sięga głowicy (brakuje ok. 1 cm przy otworze 5; koniec rury ok. 0,38 m za drutem przy A = 3,85), a w 3 schematach 074x 4050 wypada dalej niż 0,30 m od końca rury – wygląda na to, że karty liczą zaczepy izolatorów bliżej czoła niż mocowania 1701 (0,18–0,23 m); do sprawdzenia w symulatorze.
  - Otwarte: 0738/0748 przy wysięgu ze środka pasma odciąg 6002-09 nie sięga głowicy (w złożeniach A = 3,77); zaczep odciągu nad 7,30 m na 1701 (znane).

- **2026-10-15 wieczór (22:30–23:30):**
  - LOD-y części sieci podbite dwukrotnie (Jan: przeskok LOD0→LOD1 był widoczny): fazy zmieniają się na 20, 40, 100, 300, 400 m (było 10, 20, 50, 150, 200); znikanie bez zmian (400 m drobnica, 500 m reszta). Zmiana tylko w `model/Model3d.cpp` (`limits` w `assign_lod_ranges`), czeka na kompilację u Jana.
  - **100x/101x w danych** (tom 3 s. 4–11, samo podwieszenie liny nośnej w przęśle naprężenia, nieprzechylne, wyk. 1): pozioma rura 6002-(n+5) z 4050 + 4140, drugi izolator ~1,20 m niżej (100x: rozpora 6002-(n+4) z dołu do 4500-01 na rurze, nowa składanka `level_push_in` = `level_arms_in` z uchem 4500 w dół) albo wyżej (101x: odciąg z góry do 4070, składanka `level_arms_in` bez ramion). Lina 1,70 m (jak 129x, pasmo A do osi liny), rura na 1,70 + 0,0751 + 0,080 = 1,8551 (pozioma od izolatora). Na słupie w środku pasma 100x bez ostrzeżeń; 101x: odciąg musiałby wisieć ok. 8,6 m nad główką (1701 za niski). Zakres bez ostrzeżeń: zaczepy od ok. −20 do 0 cm wokół dolnej granicy pasma A. ZAŁOŻENIA do potwierdzenia: 4500-01 jest obejmą na rurze (karta 1002 rysuje go przed 4050, za nim jeszcze zaślepka), ucho w dół; 1005 ma w tabeli 7100-2 – w danych 7100-01. `td_katalog`: 100x, 101x i 108x to rzędy 11–13 (x = −110, −118, −126, zaraz po 079x), dalsze przesunięte o trzy rzędy, klucz przeliczony solverem na słupie (stary klucz miał nieaktualne ostrzeżenia 07xx sprzed Ø60). Pliki skopiowane też do `G:\Maszyna2510\data` i `scenery`.
  - **108x w danych** (23:20, s. 38–43, wyk. 2 i 4): składanka `inner_push` – ukośnik 6001-(n+1) z 4050 + 4140, u góry pozioma 6002-(n+1) do 4070 + 4400 jak 12xx; wysięg 6001 (1081–1086: -2, -2, -3, -3, -4, -5) POZIOMO od ukośnika: 4070 na ukośniku uchem w dół + 4400 w osi wysięgu (otwór środkowy 0,24 m – karta nie mówi, Jan: „dobierz, żeby było dobrze”), na końcu 4500-01, linka 4490-00 od ucha 4500 do 4140 (4140 wisi w jej linii, pętla `repeat`), ramiona od słupa na 4290-06: wyk. 2 6205-02 + 4290-22, wyk. 4 6203-01 + 4290-21. hk 1,20 (Jan: „1,20 m” na karcie to hk), izolatory 1,40 / −0,20 m (~1,60 m odstępu), oś wysięgu 0,4153 m nad drutem (4. otwór 4290 w punkcie zawieszenia ramion). Na słupie w środku pasma bez ostrzeżeń; pasmo jak w innych rodzinach (brak otworu 4400 na skrajach). Wysięg wystaje ok. 1,45 m za drut, wspornik ramion ok. 0,55 m przed końcem – na rysunku koniec wypada bliżej (~1,0 m), ale rysunek nie jest w skali. 106x (ta sama mechanika + linka pionowa i V) czeka na zestawy 6207, 126x/128x z głowicą na 6206/6209.
  - Modele 6010 (Jan, 23:20) sprawdzone z kartą 23-6010 z UZUPEŁNIENIA nr 2 (s. 52 PDF, „ukośniki rurowe specjalne dla skrajni 5,00 m”, rura □108): `6010-01…04` – zero w oku Ø17 na spiczastym końcu, rura w −Y, długość L 5350 / 5600 / 5900 / 6150 mm zgodna; `hole_1…4` co 50 mm od góry (hole_1 = L − 0,05); `slide_nom` = wymiar a (1950 / 2050 / 2150 / 2250 mm, mocowanie wysięgu pomocniczego przy hk 1,70); `slide_min` 0,158, `slide_max` L − 0,367 (zakres przesuwu obejmy); `eye` = stałe ucho z boku rury, 0,31 m od góry, 0,100 m od osi w −Z. `6010-21` = przesuwna obejma wysięgu pomocniczego (□16x45), `eye` 0,100 m w +Z. Wszystko zgodne z kartą. Uchwyt 6710 to jakby U-śruba przez dwa sąsiednie otwory, więc na 4 otworach są tylko 3 położenia montażu: hole_1+2, hole_2+3, hole_3+4 (Jan, 23:23). Ruchoma część 6710 to blacha, która obraca się po łuku U-pręta (Jan, 23:34), czyli wokół środka tego łuku, a nie na zawiasie ze sworzniem. Jan da ją osobnym modelem: zero w środku łuku U-pręta (oś obrotu = oś łuku), pusty `eye` w uchu blachy; w modelu U-śruby pusty punkt montażu w połowie między ramionami i punkt środka łuku. Solver ustawi kąt blachy w kierunku ciągu. Eksport 23:48: `6710-01` (U-śruba, fazy LOD0–2, X ±14, Y ±39, Z −126…+89 mm, punkt `eye` (0; 0; −0,0909) = miejsce zawieszenia blachy) i `6710-21` (blacha, pivot w (0; 0; −0,0909) – zgodny z `eye` 6710-01, grubość 10 mm, `eye` (0; 0; −0,1502), czyli ucho 59,3 mm pod osią obrotu). Ustalone (Jan, 23:51): zero 6710-01 = punkt montażu, w osi rury 6010, w połowie między dwoma otworami (25 mm od każdego), czyli solver stawia je w punkcie środkowym pary hole_n/hole_n+1; blacha 6710-21 obraca się wokół lokalnej osi X (Blender) w swoim pivocie. Karty 6710 jeszcze nie porównano. Karty peronowych (1031–1047, tom 3 s. 17–26) jeszcze nieprzeczytane; brak modeli 6710, 6720.
  - ZROBIONE 2026-10-16 23:45: `solve_on_pole_once` odmawia złożenia (błąd w logu, zero części), gdy zaczep odciągu z góry po ścięciu do mount_max wypada niżej niż połowa projektowego odstępu nad zaczepem ukośnika (na 1701 dotyczy tylko 1012–1015). W `td_katalog` 101x stoją na słupie podniesionym o 1,40 m (`gen_tk.py`: RAISE), peronowe o 0,76 m. Opis problemu poniżej zostaje dla historii.
  - **BYŁO DO ZROBIENIA (Jan, 23:55, zrzut z symulatora):** 101x w `td_katalog` wygląda „jak po wylewie” – rury się krzyżują, odciąg wchodzi od dołu. Przyczyna: na słupie 1701 mocowanie odciągu jest ścinane do mount_max 7,30 m nad główką = 1,70 m nad drutem, a 101x potrzebuje zaczepu odciągu 3,055 m nad drutem (rura pozioma 1,855) – zaczep ląduje POD rurą poziomą. UWAGA (Jan, 23:57: „skąd 8,65?”): 8,65 m to MOJE założenia, nie katalog: drut 5,6 m nad główką (sceneria próbna) + lina 1,70 nad drutem (przeniesione z 129x) + 0,155 (hak 4140 + ucho 4050) + „~1,20” z karty. Karta 100x/101x nie podaje ani wysokości liny, ani drutu (samo podwieszenie liny w przęśle naprężenia) – Jan (00:01): wysokość jest bardzo prawdopodobnie dobra (jak na l096: nad wysięgnikiem dodatkowy uchwyt liny nośnej). ZASADA: tam, gdzie nie ma drutu jako odniesienia, wysięgnika nie wolno blokować z góry założonym Z ani mount_max słupa – słup może stać na podwyższeniu/peronie, być krótszy i sięgać wyżej. Ścinanie do mount_max zostaje tylko na potrzeby montażu testowego; obsługa tego w edytorze – później. Poprawić: (1) solver – gdy ścięcie mount_max kładzie zaczep odciągu z góry (101x, 11xx, 12xx) poniżej zaczepu ukośnika/rury, ErrorLog i nie składać zamiast rysować bzdurę; (2) `gen_tk.py` – 101x (i inne, którym zaczep nie mieści się na 1701) na niższym drucie albo na wyższym słupie, gdy Jan go da.
  - 7010-2 (peronowe) = 7010-01: różnią się tylko mocowaniem (śruby), pomijamy (Jan). 6007-11 jest w `components` (KONCEPCJA miała „jest?”).
  - Rodzina I (1267–1269 s. 152–154, 1287–1289 s. 168–170) to NIE jest prosta głowica na ukośniku: to mechanika rodziny G (106x s. 32–37, 108x s. 38–43). Szczegóły i pytania w KONCEPCJA.md, punkt 7.
  - Strony tomu 3: 1002–1005 s. 4–7, 1012–1015 s. 8–11, 1022–1026 s. 12–16, 1031–1033 s. 17–19, 1036 s. 20, 1037 s. 21, 1041–1043 s. 22–24, 1046–1047 s. 25–26, 1052–1056 s. 27–31, 1061–1066 s. 32–37, 1081–1086 s. 38–43, 1091–1099 s. 44–52; 1263–1269 s. 148–154, 1270–1274 s. 155–159, 1277 s. 160, 1280–1289 s. 161–170.
- 2026-10-15 00:10: 6001, 6002, 6003 mają Ø60 (Jan) – pole `radius` części (domyślnie 0,019), w danych 0,030; wspornik ramion bierze promień z rury; 071x/072x na 4290-06 (otwory pasują). Jan: 4290 może wymagać dociśnięcia opasek, żeby ładnie leżał na rurze. Przegląd tomu 3 dział 1000–1099 i plan na resztę wysięgników: `KONCEPCJA.md` w tym folderze. Przypomnienie dla Jana na 2026-10-15 18:00 (oględziny td_katalog).

## Peronowe 103x/104x (2026-10-16 wieczór)

- W danych: 1031–1033, 1036, 1037, 1041–1043, 1046, 1047, wyk. 1 i 2 (tom 3 s. 17–26), składanka `platform`. Wszystkie 20 składa się na słupie 1701 bez uwag (słup na peronie +0,76 m; w `td_katalog` rzędy 103x i 104x, `gen_tk.py`: PLATFORM).
- Mechanika (ustalona z Janem po podglądzie 3D): ukośnik 6010 uziemiony (rura z polimeru – zaczep może zejść nisko, nawet metr nad ziemię; dotyczy TYLKO peronowych), oko na zawiasie 4610; odciąg 6007-NN na szekli 4700 bez izolatora do stałego ucha 6010 przez 4400-02. Nowy krok `platform strut_mount stay_mount messenger` (C++): dla każdej pary otworów pod U-śrubę 6710 i każdego otworu 4400 szuka obniżenia zaczepu ukośnika, przy którym kolumna (blacha 6710-21 – 7020 – 6720 – 4140, łącznie 0,536 m od osi blachy do liny) sięga liny; kolumna odchyla się swobodnie (Jan: po to jest to mocowanie). Wybór: najmniejsze obniżenie, potem kolumna najbliżej pionu. Wartości `strut.drop`, `stay_end.hole`, `column.tilt`. Na słupie mocowanie ukośnika idzie za obniżeniem (drugie przeliczenie w `solve_on_pole_once`, jak `stay_mount.shift`).
- Opaska 6010-21 ustawiana `level` tak, żeby wysięg 6111 (izolator 7010-01 poziomo) był na wysokości zestawu ramion (0,22 / 0,228 / 0,2297 nad drutem, rejestracje 103x-N do słupa, 103y-N od słupa). Wymiar a z karty 6010 (1,95…2,25) jest tylko punktem `slide_nom` – przy nim wysięg wypadał ok. 0,45–0,5 nad drutem i łapki nie sięgały.
- 4140 stawiany wprost (`place … clamp_up +z`), 7020 zerem przy 6720 (Jan: wcześniej oba do góry nogami); 7020 obrócony o 90° (`roll`) – do sprawdzenia w symulatorze.
- Modele: 6010-01…04 i opaska 6010-21 obrócone przez Jana (ucho odciągu +Z nad osią, ucho opaski −Z pod rurą) – składanka bez obrotów. Kroki `flip` (pół obrotu wokół osi części) i `snap` (środek pary otworów) zostały w C++, w danych nieużywane. Jan obejrzał peronowe w symulatorze 2026-10-16: „wyglądają spoko”.
- Decyzje/poprawki katalogu: 1036 – w tabeli 6010-1, przyjęte 6010-3 jak bliźniacza 1046 (z 6010-1 się nie składa) – ZAŁOŻENIE do potwierdzenia przez Jana; 1041–1043 wyk. 2 – w tabeli ramiona 6205, przyjęte 6204-02 na 4250-04 (Jan: błąd katalogu, mocowanie stałe). 7010-2 = 7010-01.
- Drugi typ peronowych (zdjęcie z Bobrów: dwie opaski na okrągłym słupie, stromy ukośnik, odciąg prawie równoległy, wysięg pochylony) – nie ma kart; na później, gdy będą dane.
- Podgląd 3D (artefakt „Peronowe 1031 i 1036”) budowany skryptami poza repo z modeli t3d i wyniku solvera.
- Wymaga przekompilowania exe: tylko `world/catenary_cantilever.cpp` (nagłówki bez zmian).

## Git i edytor (2026-10-16 23:55, gałęzie 2026-10-17 00:45)

- Źródła Jana w `C:\Maszyna` są z mastera MaSzyna-EU07/maszyna z ok. 2026-09-23 (b1bdd42; pliki Event.cpp, mtable.cpp, MdlMngr.cpp zgodne co do bajtu). Aktualny master (c7f9796, 2026-10-16) zawiera już wbudowany edytor z `feat/modern-editor`.
- Konstrukcje wsporcze robimy sami (kolega zajęty rendererem GL 4.6). Koncepcja edytora: `KONCEPCJA_EDYTOR.md` w tym folderze.
- Repo robocze: fork **`Jano211/maszyna_`** (remote `origin`; `upstream` = MaSzyna-EU07/maszyna). Stary fork `Jano211/maszyna` zostaje nieużywany (Jan nie chce go jeszcze kasować; wisi tam przypadkowa gałąź `siec-trakcyjna`). Push działa przez aplikację Claude na GitHubie (zainstalowana u Jana).
- Gałęzie w `maszyna_`, wszystkie od mastera c7f9796:
  - `siec-trakcyjna` – sieć trakcyjna (world/catenary_*, tests/catenary, mat_wire.frag) + scalone wspólne pliki (CMakeLists, driveruipanels, Model3d, oba renderery, simulationstateserializer, Globals, Traction).
  - `bujanie` – cherry-pick 965ce11: bujanie pudła, styki szyn z łubkami i przerwami, szarpnięcia na krzyżownicach.
  - `radio` – cherry-pick 19e2e7f: radio w kabinie.
- U Jana: GitHub Desktop, klon w `C:\MaszynaGit` (fork ustawiony „For my own purposes”, submoduły w `ref\` pobrane). Build: `setup.bat`, potem `build\` z `cmake .. -G "Visual Studio 18 2026" -A x64` (ustawienia jak w `C:\Maszyna\build`: domyślne, Python 3.14 z AppData), Release w VS. `C:\Maszyna` zostaje jak był.
- Praca od teraz: Claude commituje i pushuje na właściwą gałąź, Jan robi Fetch/Pull w GitHub Desktop i kompiluje. Pliki danych do symulatora (`G:\Maszyna2510`) nadal zapisywać przez nowy folder w outputs.
- Uwaga: na Windowsie nazwy plików nie rozróżniają wielkości liter – w repo nie może być par typu `Siec_Test.scm`/`siec_test.scm`.

## Następny krok

1. Pierwsza próba w symulatorze (2026-10-11, `td_wys.scn`, 69 wysięgników): części stoją na miejscu, osie dobre, obrót `7020` na szekli dobry (+90 st. zostaje), wydajność bez odczuwalnej różnicy. Do zrobienia po niej: klatki na `td_wys2000.scn`; punkty łączeń haków (Jan: zero haka ma leżeć na krawędzi, którą hak styka się z drugą częścią, nie w osi) i w ogóle katalogowe punkty mocowań, które nie schodzą się ze sobą. Pułapki z tej próby: dyrektywa `catenary` ma stać przed `FirstInit` (exe radzi sobie też z późniejszą, od wersji z 21:00); niezamknięty komentarz `/*` w scenerii połyka wszystko do końca pliku bez słowa w logu; Starter przepisuje scenerię do `$<nazwa>.scn` i to ten plik czyta exe.
   Poprawki punktów styku po tej próbie (w danych, modele bez zmian): `4140-01` `hook` 8,5 mm wyżej niż punkt modelu (Jan po obejrzeniu w symulatorze: jest dobrze), `4050-01` `eye` 0,080 zamiast 0,070 (hak leży na dolnej krawędzi ucha), rury `6011` dostały `hook 0.02 0` (na uchu leży krawędź haka 2 cm od zera w +Y, drugi centymetr dobrany w symulatorze; solver przesuwa rurę); 2026-10-13 zmniejszone do `hook 0.015 0`, bo przy 2 cm hak wbijał się w uchwyt (Jan); po poprawce leży idealnie (Jan, 20:17). Po tych poprawkach uchwyt główny zgadza się ze złożeniami z Blendera do 1 cm (było ok. 2 cm). Zasada na przyszłość: punkt łączenia haka i ucha to krawędź styku, nie oś.
2. Modele zestawów ramion odciągowych i ich wpięcie.
3. Wysięgnik z wpisu z konstrukcją wsporczą: punkt drutu i liny z końców przęseł, czoło słupa z rejestru konstrukcji, głębokość mocowania (Jan jeszcze nie podał; z przemiatania wychodzi 15–20 cm), dobór karty z odległości. Do tego potrzeba od Jana słupa z wymiarami.
4. Karty 07xx, 10xx, 12xx (czytać karty tomu 2 i 3; 10xx i 12xx bez złożeń z Blendera).

## Testy poza exe (ten folder)

Budują się na Linuksie bez źródeł exe, dzięki atrapom nagłówków w `mock/`. Uruchamiać z katalogu zawierającego `world/` i `tests/catenary/`:

```
sh tests/catenary/build.sh
tests/catenary/t                       # 5059 długości wieszaków z katalogu; błąd śr.kw. 0,48–1,11 cm, 2,27 cm dla kodu 32
tests/catenary/ts                      # parser podwieszeń i rejestr konstrukcji
tests/catenary/sim tests/catenary/data < tests/catenary/td_spans_2C120-2C-4.txt   # cała sceneria td: Y, kotwy, bryły, materiały
tests/catenary/tsc tests/catenary/data tests/catenary/siec_test.scm               # wczytanie pliku podwieszeń i wiązanie nazw
tests/catenary/tc tests/catenary/data                                             # solver wysięgnika: 163 złożenia 11xx z Blendera, przeliczenie na układ scenerii
```

`data/` w tym folderze to kopia plików typów sieci, które symulator czyta z własnego `data\`. Po zmianie plików `world/catenary_*` skopiować je do roboczego katalogu i puścić wszystkie pięć testów przed zapisem na dysk Jana.

## Gdzie jest reszta

- Plan projektu: dokument Claude Docs „projekt `9fe464b2-f32e-4a53-b0e0-37b71c6c6258`".
- Etap zero wysięgników: `tests/catenary/etap0/` (`zlozenia.json` z 300 zespołami złożonymi z części katalogowych, `zlozenia_czesci.csv`, `zlozenia_przeglad.csv`, `zestawienie_czesci.csv`, `uwagi.txt`). To dane wejściowe do solvera wysięgnika; zacząć od `uwagi.txt`.
- Scenerie testowe `td*.scn` (124 przęsła z typami i nazwami) i paczka `siec_exe_paczka3.zip`: Jan ma je z poprzedniego czatu.
- Źródła faktów: katalog sieci (karta 0002 naciągi, karty 0570–0579 wieszaki), artykuł Koroblowskiego z TTS 10/2004 (2C120-2C-3, przęsło 70 m).
- Źródła typów sieci i ich wiek: stary katalog Kolprojektu `kolprojekt1.pdf` (karta 13-0002 wyd. 1978: YpC120-2C 1, YpC95-2C 2,
  C120-2C 3, C95-2C 4, SKB70-C 5, YC120-2C i YC95-2C – uelastycznione 3 i 4); Katalog ESN `z- KATALOG 1..6` – ok. 2003 (Jan
  2026-10-31: „chyba”; C120-2C 3, C95-C 10, YC120-2C150 20, YwsC120-2C 26, YwsC120-2C-M 30, 2C120-2C-3 32, 2C120-2C-4 35);
  Kolprojekt 2010 (YC150-2CS150 36, YC120-2CS150 37). Głowacki – podręcznik (2C120-2C na CMK od 1976), nie źródło typów.
- Katalogi PDF: `E:\SYF\INNE\PDF\Katalog ESN` (`z- KATALOG 1..6 -z.pdf`; karty 1100–1199 w tomie 3 od strony 55, części 4000–7999 w tomie 5; skany bez warstwy tekstu, czytać jako obrazy).

- 2026-10-23: słupy betonowe przy rozjazdach. `polegroup ... no_switch` w traction_catalog.txt (p_concrete: 1701 1711): słup takiej grupy przy rozjeździe (tor słupa jest rozjazdem albo ścieżka rozjazdu < 8 m od stopy, kSwitchRange) – podgląd i postawiony słup na czerwono, podpowiedź „BŁĄD: słup … nie może stać przy rozjeździe”, napis „… przy rozjeździe!”. Stawiać wolno (Jan sam zmienia typ – zamienników stalowych za dużo, decyzja Jana). Wynik dla postawionych słupów w pamięci (m_switch_checks), lista rozjazdów odświeżana przy zmianie liczby torów. 1711 nie ma jeszcze w traction_supports.txt.
- 2026-11-22: uszynienie ręcznie i wspólne mocowanie na styku sekcji. Zakładka „Uszynienie”: przycisk „Uszynienie ręcznie: klikaj słupy po kolei” (earthing_manual) – LPM kolejne słupy, Enter/przycisk tworzy, Backspace zdejmuje ostatni, Esc porzuca; zapis jako lista słupów (`poles …`, tryb listy), końce wg combo „Końce”. Odcinki listy bez przęsła łańcucha (np. przez bramkę) rysuje earthing_loose_pieces (właściciel: przęsło przy słupie k, inaczej k+1). Połączenie sekcji „na jednym słupie” (joint 2, kotwienie 0491 / 23-0419 obu stron jednego mocowania): sekcje kończą i zaczynają się na tym samym słupie; earthing_shared_anchor szuka drugiej sekcji tej samej linii zakotwionej na tym słupie, wysokość mocowania bierze od niej, uchwyty stawia tylko sekcja o niższym indeksie (bez dubli), przód = tył. „Podziel na pół” przy joint 2 dzieli na środkowym słupie.
- 2026-11-22: panel łańcucha czyta ustawienia łańcucha (catenary_chain_take) za każdym razem, gdy go pokazuje (poza wpisywaniem w pole) – wcześniej zaznaczenie przez słup/wstawienie/kotwienie zostawiało domyślne i np. zmiana zasilacza przepisywała typ sieci na C95-C. catenary_chain_apply(Fields) zmienia tylko pola ruszone w panelu (kChainNetwork/Material/State/Power/Voltage).
- 2026-11-22: dział 0600 cały (szczegóły w ZASILANIE.md „Dział 0600 – przegląd”): łącznik 0640 dla 1/2 (stara 0601) i 36/37 (2010); `connection <podw.> 0642|0648|0650|0652 <łańcuch|sekcja> [at m]` w łańcuchu (0654/0659 – linka do każdego przewodu przy 32/35/36/37); odłącznik `card 0661…0677 [on <podw.>] [height <m>]`, `to cable -` – zaślepki zespołu (disconnector_frame_of/assembly/cable/solid), rysowane z przęsłem łańcucha „od” (disconnector_span, refresh_disconnector przy zmianie odłącznika i łańcucha „do”), na zwisie bramki – na bliższej nodze, linka po dźwigarze z 4820-3 co 3 m (kSupportStep, kBeamDepth 0,9 ZAŁOŻENIE); przewód rozdzielczy = sekcja uszynienia z `L185` / `2xL185` / `3xL185` (line_point_near). Edytor: panel łańcucha „Połączenia elektryczne…” (6 rodzajów), Zasilanie – karta, „Na słupie”, „Kabel zasilacza”.
- 2026-11-22: odgromnik na drugą stronę słupa: `arrester_away` we wpisie słupa (za `arrester`), w składaniu `local` z odwróconymi X/Y modelu (obrót 180° wokół osi słupa, linka i przyłącze z nim), przycisk pod suwakiem „Arrester lower by”.
- 2026-11-23: rozbiórka sieci (Jan: linie z rozebraną siecią). Łańcuch `dismantled wires|looted|poles` (0..3), słup `dismantled intact|wires|looted|poles` (wyjątek; bez wpisu -1 = jak łańcuch, suspension_dismantled bierze najdalszy stan łańcuchów słupa). Łańcuch > 0: make_span bez przęseł (bez drutów/styku/prądu), bez kotwień (assemble_anchor) i kotwienia środkowego. Wysięgnik (dismantle w assemble): bez uchwytów drutów (wire_fitting: messenger*, cord*, arms*, second*, contact*, link*, registration*, wire*), odciąg pomocniczy zwisa pionowo (hang_steady - oś rury = kolumna obrotu najbliższa kierunkowi zaczep-ramiona), przechylny (karta/100 != 12) obrócony losowo ±75° na zawiasach (turn_by_hand + loose); looted: 30% bez wysięgnika, 60% bez odciągu pomocniczego, bez odgromnika (dismantle_random = FNV nazwy słupa, stałe); poles: pole_fitting (słup, fundament, *_mount/_back/_rod/_hinge/_console). Kołysanie na wietrze - jeszcze nie (części to modele statyczne). Testy catenary budować z -std=c++20 (std::erase_if).
- 2026-11-23: rozebrana sieć - liny uszynienia / przewodu wzmacniającego zostają (Jan): łańcuch dismantled > 0 ma przęsła-nosiciele (carrier_body: 10 m pod przewodem - pantograf szuka drutu nad sobą, gap contact/messenger na całej długości, zasilacz none); overlap_span, crossing_candidates, chain_connections, disconnector_cable pomijają rozebrane łańcuchy; span_extras na nich tylko lina uszynienia. Kołysanie (catenary_scene_sway z simulation.cpp co krok, wiatr simulation::Environment.wind()): wysięgniki przechylne rozebranej sieci (loose_parts - części z położeniem przed obrotem, zapamiętane w assemble), najwyżej 2 najbliższe kamery do 100 m, od 8 m/s, pełne ±10° przy 16 m/s, siła za wiatrem łagodnie; catenary_part_place (location + Angles + ++scene::node_state_version - renderer odnawia kopie egzemplarzy, tylko gdy się kołysze); skrzypienie przy zmianie kierunku: catenary_part_creak, plik sounds/siec_trakcyjna/skrzypienie(.ogg/.flac/.wav) - bez niego cisza, raz w logu.
- 2026-11-24: tekstury wymienne wysięgników (Jan: siec_new / _used / _old / _extreme w textures/siec_trakcyjna): domyślna tekstura osprzętu fitting_default() = siec_new, gdy jest (.mat/.dds/.tga/.png), inaczej dawna siec (z nią uszynienia/odgromniki brały skin_default, z siec_new biorą *_new); edytor: lista tekstur catenary_skins tylko z plików .mat (bez siec_ao i kopii), domyślna w etykiecie z catenary_scene_fitting_skin().
- 2026-11-24: rozbiórka - ustawienia słupa: dismantled_steady hang|off (-1 jak wypadnie), dismantled_insulators strut|stay|both (przy zdjętym wysięgniku izolator ukośnika zwisa z zawiasu, odciągu ze strzemienia stay_shackle; hang_part), dismantled_turn <±75> (bez - losowy, klucz losowania = nazwa + położenie słupa, bo słupy bez nazwy miały ten sam obrót). Teowniki: odciąg pomocniczy zwisa razem z głowicą 4350-01 (obrót wokół jej zera). Edytor: render_catenary_dismantled_ui pod „Rozbiórka tu”, gdy słup jest rozebrany (catenary_scene_dismantled).
- 2026-11-24: izolator ukośnika zwisający z zawiasu - odchylenie dismantled_tilt (±75, bez wpisu 30 od słupa; hang_part Tilt), suwak w ustawieniach rozbiórki słupa.
- 2026-11-24: stan rozbiórki 4 "construction" (w budowie): łańcuch bez drutów jak przy rozbiórce, wysięgnik kompletny, linki odciągu pomocniczego zdjęte, odciąg pomocniczy z ramionami i uchwytami obrócony wokół zaczepu (teowniki: głowicy 4350-01) równolegle do ukośnika (kąt ukośnika z kierunku do uchwytu liny - teownik 6101 jest wygięty; odciągu z osi rury modelu, axis_angle) i 6 cm pod nim. Bare = stan 3 (nie >= 3), odgromnik zdejmowany tylko przy 2.
- 2026-11-24: kołysanie bierze wiatr przyziemny z pogody (cloud_velocity / 1,5, odwrotność METAR) + wiatr otoczenia jako podmuchy; Environment.wind() sam to losowe 0-4 m/s bez ustawień (Jan: „wiatru się nigdzie nie da ustawić”).
