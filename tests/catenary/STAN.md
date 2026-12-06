# Sieć trakcyjna MaSzyny – stan projektu (kopia)

Kopia dokumentu Claude Docs „Sieć trakcyjna MaSzyny – stan projektu” (https://claude.ai/artifact/4wfYH2CuZLmvvHRGgtiNry), stan 2026-12-06.
Dokument jest główny: każdy czat o sieci zaczyna od niego, dopisuje do niego zmiany i odświeża tę kopię (eksport do markdown).
Szczegóły pojedynczych zmian: PRZEKAZANIE.md (START TUTAJ).

## W skrócie

Nowa sieć trakcyjna w exe MaSzyny działa od drutów po zasilanie: przęsła liczone fizyką, ok. 450 kart wysięgników składanych solverem z klocków, słupy, bramki, kotwienia, uszynienia, LPN, odłączniki i podstacje, wszystko stawiane w edytorze (F6). Projekt trwa od 11.10.2026. Najwięcej otwartego jest w trzech miejscach: modele drobnicy i konstrukcji, sprawdzenie w exe ostatnich tygodni pracy oraz przypadki nietypowe z terenu.

- **Zasada:** wszystko jak w rzeczywistości, wg kart Kolprojektu (2003 i stary 1973) i katalogów ESN; gdy czegoś nie ma w papierach – ZAŁOŻENIE na oko, opisane w kodzie.
- **Podział pracy:** Jan robi modele (Blender, t3d, Substance Painter), Claude kod i dane.
- **Gałęzie:** praca na `siec-gl46` w Jano211/maszyna_, merge do `wszystko-gl46` (to kompiluje Jan). Baza: renderer GL 4.6 kolegi (feat/gl46-migration); stary GL 3.3 nie jest rozwijany.
- **Pliki:** sieć w osobnych plikach dołączanych wpisem `catenary <plik> endcatenary`; dane w `data/traction_*.txt`; notatki w `tests/catenary/*.md`.
- **Stan exe:** dużo rzeczy z ostatnich tygodni jest w kodzie, ale niesprawdzone w symulatorze (lista niżej).
- **6.12 15:00:** przyłącze 13-0885 płasko z tulei i garb pośrodku, suwak na minus przekłada zacisk za słup; zwory rozjazdowe krótkim „S”; sieć w budowie bez zastrzału 6506; Delete usuwa bramkę; 1901 jako słup z wymiarami z modelu (wysięgnik trafia w lico); minimapa z północą u góry.
- **6.12 14:00:** łączniki 0640 / 0642 / 0648: każda linka z przekroju w swoim miejscu (zaciski dalszych linek mijały linę), linki między łańcuchami wiszą z luzem w dół (0640 0,35 m, rozjazdowe 0,50 m - na oko) zamiast łuku w górę, bez dużych pętli; linki z końcówek 6160/6161 i z zacisków na linach wychodzą prosto 3 cm i łagodniej się łukują; 6830 na rogu słupa. Uszynienie indywidualne odłożone (plan w PRZEKAZANIE.md).
- **6.12 13:30:** odgromnik: uchwyt równoległy i linka do liny nośnej liczone na narysowanym przęśle, 1 m od słupa (wcześniej z punktu uchwytu liny - nie trafiały), odgromnik nie obraca się już z wysięgnikiem od temperatury; linka do uszynienia z zaciskiem 5630-8 na linie (ZAŁOŻENIE: karty 0681/0683/0684 tej linki nie pokazują) jako opcja tylko na betonach (`arrester_earth` słupa; na stalowych jej nie ma) z suwakiem „od słupa” (`arrester_earth_at`); zwiernik na tylnej ścianie słupa, przewód z ostatniego punktu prowadzenia w 5180, uchwyty 6830 obrócone o 90° w lewo; bryły zastępcze z poprawnymi normalnymi (świeciły od środka); `top` 161x = wysokość modeli (+1,8 cm); bieżnia wspólna przęsła naprężenia od 50% krótszego przęsła (było 70%, lk61 ma ok. 63%). Dane: 7310-01.t3d ma na sztywno teksturę `siec_trakcyjna\siec` (różowy) - do poprawy w Blenderze (Map -1). lk61: duble i słupy WN poprawione w danych (G:).
- **6.12 01:20:** dawne zaciski Y 5520-6/7/8 przerobione przez Jana na `y_start`/`y_end` jak nowe (Y szła w otwór liny nośnej); otwarte: wykrywanie przęsła naprężenia na lk61, odsuw 0,30 → 0,31 na łuku z przechyłką.
- **6.12 noc, dalej:** odgromnik na 166x odzyskał teksturę (`skin` słupa stał za `arrester` i parser brał go jako teksturę odgromnika); 1901 jako słup ma w edytorze wszystkie `bramki_*`; Y we wszystkich sieciach z Y także na przęsłach krótszych niż w katalogu (Y 7 m); łańcuch z jednym podwieszeniem i kotwieniem jest poprawny (sieć B czterosłupowego przęsła naprężenia), automat przęsła stawia wtedy łańcuchy i kotwienia; przyciski „Przelicz łańcuch” i „Przelicz całą sieć” (też wykrywanie bieżni wspólnej przęseł naprężenia); zastrzał 6506 domyślnie na nowych wysięgnikach rurowych.
- **6.12 noc:** śnieg z powrotem w poprzednim wyglądzie (relief z pochodnych ekranowych), zostały poprawki: ilość z siatki, nie z normal mapy, i szyna zwisów z nóg bramki; słupy 1901-0X stawiane jako słupy: tekstura bramek (bramki_new1) i obrót o 90°, 166x z teksturą etg_dwuteo_pal (bez tekstury Map -1 świeciło na różowo); scalanie dwóch odcinków tej samej linii (uszynienie, LPN, przewód wzmacniający) w panelu uszynień: najbliższe końce, słupy między nimi po drodze przez łańcuchy.
- **5.12 po północy:** uwagi edytora: odsuw może wyjść z pomiaru 1,5 cm ponad granicę bez błędu (0,30 pokazywało 0,31), promień przęsła z toru przy obu słupach (koszowe i przejściowe - większy, jeden koniec na prostej - prosta), przy rozjazdach żadnych uwag o odsuwie i przęśle; zmiana temperatury łańcucha po kawałku: kotwienia i wysięgniki, potem po jednym przęśle wczytanym w miejscu, kotwienie środkowe, po jednym przęśle części.
- **5.12 późna noc:** 4590 czyta ucha `eye_1`/`eye_2` i bierze teksturę bramki; kotwienie stałe na zwisie bramki (43-0463: 4590-02 pod dźwigarem, łańcuchy z ucha na szaklach 4720; na rozkradzionej 4590-03); V kotwienia środkowego przesuwane tak, żeby uchwyty były ≥0,25 m od wieszaków; luz liny przy słupie środkowym 0,10 m (było 0,25); zwiernik na końcu sekcji uszynienia (`holder <słup> limiter near|far`, karty 23-0891/0892; zwiernik, wspornik 6810 i 6621 jako bryły zastępcze, 6830/6160-7/6161-7 z modeli); przyłącze 13-0885 przesuwane wzdłuż liny (`jumper_shift`, ±1 m), na słupach 161x w osi słupa z końcówką 6161-8; łącznik między łańcuchami łagodniej wychodzi z zacisku, linki z losowością; śnieg: relief liczony w świecie (bez artefaktów), mocniejszy, grubość z siatki, nie z normal mapy (znikał z bliska); zwisy biorą szynę z nóg bramki (były całe w śniegu).
- **5.12 noc:** zmiana temperatury: wysięgniki obracane na miejscu (bez składania od nowa), przeliczanie po kawałku od kamery, dalej niż 2 km czeka; składanie wysięgników ok. 40% szybsze.
- **5.12 wieczór:** rozbiórka kotwień: przegub zostaje w uchwytach, rolki nie wchodzą w słup, wózek rolek szeregowych pionowo; mostek kotwienia przewodu wzmacniającego (taśma Al, łuk, końcówka 5630 - bryły zastępcze).
- **5.12 popołudnie:** esowania kotwienia środkowego przez dolny otwór 5560/5570 (wchodziły w otwór liny nośnej), lina przy słupie środkowym też; śnieg: mniej wysoko i na cienkich przekrojach, matowy (specular), własna rzeźba (wysokość warstwy ~1,2 cm, bump normalnej z pochodnych ekranu).
- **Ostatnie (6.12 19:15, exe niesprawdzone):** We na płaskowniku i opcjonalnie nad ukośnikiem (do odciągu, na pręcie hak), linka V przy samej linie trafia w linę, uwagi Iet-107 (łuk 0,40, 10 % przęseł) tylko tam, gdzie obowiązują, numery słupów i guzik kotwienia środkowego. Podpowiedź typu sieci z wykazu PLK (linia, km, tor) na stronie Druty; lk61 przestawiona na YwsC120-2C / -M.
- **Ostatnie (6.12 20:45, exe niesprawdzone):** sama lina nośna – lina i wieszaki liczone jak w całej sieci (trafiają w uchwyty), kotwienie w budowie w kierunku liny (nie zwisa), pracujące bez izolatora i wyrównywacza przewodów, dźwignia pochylona 45° w stronę liny; w budowie i przy samej linie bez łapek na odciągu pomocniczym.
- **Ostatnie (6.12 20:00, exe niesprawdzone):** nowy stan rozbiórki „sama lina nośna” (`dismantled messenger_only`) – lina zakotwiona z wieszakami albo bez (`dismantled_hangers off`), bez przewodów jezdnych, wysięgniki jak w budowie albo bez odciągu pomocniczego; kotwienia bez ciężarów albo „pracujące, z ciężarami” (`dismantled working`). Linka podwiązania w budowie obok 4210, pętla na łapkach i zwisający koniec.
- **Ostatnie (6.12 19:10, exe niesprawdzone):** sieć w budowie – linka podwiązania co najmniej 20 cm z kauszą przy uchwycie liny, naddatek pętlą wokół rury obok 4210, w dół pętlą na łapkach i koniec zwisa pionowo; odgromnik – uchwyt linki na linie nośnej z suwakiem odległości, na minusie w przęśle po drugiej stronie słupa (`arrester_lead_at`).
- **Ostatnie (6.12 18:30, exe niesprawdzone):** przęsło naprężenia z szablonu – na słupach krzyżowych przewód idący do kotwienia od strony słupa, pracujący od toru (na K1 było odwrotnie); sieć w budowie – linki z kauszami rysują się na przęśle bez drutów, uchwyty przewodów na rurze (120x) obracają się z rurą; uszynienie przechodzi przez przęsła naprężenia (także czterosłupowe); temperatura obraca wysięgniki po jednym na klatkę. Otwarte: uszynienie na betonach (które mocowanie – ESN-2141 / 2510 / 2635A?), zwis po dźwigarze półbramki, śnieg bez rzeźby.
- **Ostatnie (6.12 17:00, exe niesprawdzone):** zwiernik na bocznej ścianie słupa po stronie przeciwnej do liny uszynienia (lina z lewej – zwiernik z prawej, przód do toru), 6830 na tylnym rogu po tej stronie; kausze odciągów drutu przy izolatorze płasko (obrót o 90°); zaznaczona półbramka ma suwak „Lico od osi toru”, a zmiana jej wysokości przesuwa w pionie zwisy na dźwigarze; w przęśle czterosłupowym kotwa jednej sieci może stanąć na słupie drugiej; przycisk „Usuń cały łańcuch” (kotwienia, słupy tylko tego łańcucha, łańcuch – jeden krok Ctrl+Z). Otwarte: słupy „zerowe” przęsła czterosłupowego zamienione (czekam na kartę / screen), przeciąganie zwisów po dźwigarze, linki i uchwyty Z w sieci w budowie, uszynienie przy przęśle naprężenia, uszynienie na betonach, śnieg bez rzeźby, temperatura.
- **Ostatnie (5.12):** poprawki po exe: 5440 obrócone uchem do linki; kotwienie środkowe liczone na narysowanych przęsłach (5560/5570 na linie, 6410 na przewodzie 1 / 2); sieć w budowie (bryły linek na nosicielu, 4210 na rurze, goły naddatek owinięty wokół rury); odciągi sieci wg kart (ucho 4270 w ramionach, jedna lina, 5270-3 przy słupie, owinięcie na 6303-7); śnieg - na G: brakowało nowych shaderów.
- **4.12:** linka V jedną linką z kauszą, linki ramion 106x, kausze 6305 + ściski 5290, złączki 5270, uchwyty równoległe 5560/5570, zaciski połączeń prądowych 6601/6605, ciemniejsza miedź.

## Co jest (zrobione w kodzie i danych)

Kolumna „exe”: OK = Jan widział w symulatorze, NS = w kodzie, niesprawdzone w exe.

| Obszar | Co działa | exe |
| --- | --- | --- |
| Druty i przęsła | Fizyka liny nośnej z wieszakami; typy sieci z `traction_<symbol>.txt` (15 symboli + C95-2C, Yp, YC, SKB70-C); Y tylko przy sąsiadach z Y; dwie liny nośne (2C120-2C); rozstaw 8 cm, 10 cm przy 6207/6208; przęsła pochyłe; lina wyciągana na zewnątrz łuku | OK |
| Wygląd drutów | Bryły z bliska, miedź / AFL / stal w 4 stanach, `traction_materials.txt`; przewód profilowany Djp (przełącznik w eu07.ini); zaślepki końców | NS |
| Drobnica przęsła z modeli | 5420 / 5440, 5520, 5310, 5430, 5380; kausze 6301 + złączki 6311 + kutasiki na wieszakach; zlepione w jedną bryłę przęsła z teksturą `druty_osprzet_*` | NS |
| Wysięgniki rurowe | 07xx, 10xx, 11xx, 12xx z tomów 2–3 składane solverem z klocków; izolatory 25 kV, -cro, żywiczne 7600–7630; poprawki z terenu; zagnieżdżone i do 6 wysięgników na słupie | OK (nowsze NS) |
| Teowniki | 356 schematów 01xx i 09xx ze starego Kolprojektu, zamienniki izolatorów, poprawki z gruntu | OK |
| Linki wysięgników | Linki proceduralne Cu; linka V jedną linką przez kauszę przy 4210, końce na faktycznej linie; linki ramion 106x z 5440; odciąg linowy 9832-2 z kauszą 6305 i ściskami 5290 | NS |
| Słupy | 161x na palach, 1665–1667, 1701 i 1711 (warianty UV 01–04), maszty bramek, fundamenty wylewane 1311 (pierwsze); przechył w poprzek toru; `pole_lift`; odciągi prętowe słupów do ziemi; śnieg i pył shaderem | częściowo NS |
| Bramki | Maszty 30xx/31xx, dźwigary, zwisy 4850 / 4840 / ESN-544, bramki wieloprzęsłowe, półbramki 1901 i ESN-540, odciągi nóg bramek | częściowo NS |
| Kotwienia | Ciężarowe 0461, rozdzielone, szeregowe, stałe 0403/0413/0423, środkowe 0406/0408/0416/0418 z uchwytami 5560/5570, stare 0454 i ESN-2025; rozbiórka | częściowo NS |
| Przęsła naprężenia i rozjazdy | Szablony 0060/0062/0068/0078, izolowane przęsła, łączniki 0640 (proceduralne), skrzyżowania z ogranicznikiem 0561, obrót wysięgników od temperatury | NS |
| Odciągi sieci | Karty 0311–0326 (ucho 4270 w ramionach, jedna lina przez uchwyt, kausza + 2 x 5270-3 przy słupie, owinięcie na 6303-7 + 2 x 5270-3 na linie nośnej), odciągi wielotorowe | NS |
| Uszynienia, wzmacniające, LPN | 6130/6131/6132, przewody wzmacniające 0301 z 49xx, kotwienie 0419, LPN z mocowaniami CXXX, stan lin sekcji | NS |
| Zasilanie | Solver obwodu DC, podstacje i kabiny z wyłącznikami, odłącznik 7430 z modeli, izolatory sekcyjne, odgromniki 7310, tryb uproszczony | NS |
| Edytor (F6) | Stawianie łańcuchowe, dobór karty z pasma A, katalog konstrukcji, zygzak, suwaki na żywo, edycja łańcucha, wskaźniki We, Widok → Sieć trakcyjna, strona Zasilanie | częściowo NS |
| Konwersja scenerii | Częstochowa (1021 podwieszeń), `tests/catenary/konwersja/` | OK |

## Czego nie ma albo jest prowizorycznie

**Niesprawdzone w exe:** poprawki z 5.12 (5440, kotwienie środkowe, sieć w budowie, odciągi sieci, śnieg po wgraniu shaderów); drobnica z 4.12 (linka V, linki ramion, 6301/6305/6311/5290/5270/5560/5570, kutasiki, miedź #E39680); końce linek na mocnych załamaniach; zasilanie (podstacje, kabiny, 7430, tryb uproszczony); LPN, wzmacniające, uszynienia, We; półbramki ESN-540, betony, fundamenty wylewane, odciągi prętowe, śnieg; rozbiórka kotwień i lina kotwienia na gruncie; Djp, zaślepki, uchwyty odległościowe.

**Bryły zastępcze i założenia:** łącznik 9861-1, 4590 przy 0416; lina kotwienia środkowego w osi liny nośnej (nie 3 cm niżej); linka łączników płasko przez tuleje 6601/6605 (40 mm), 0640 bez 9861-1, omija wieszaki (4.12, exe niesprawdzone); 6305 bend 24 mm, 5290 co 7 cm, obejma 4210 w budowie najdalej 10 cm od końca rury, owinięcie naddatku 1,5 zwoju, podkładka 6303-7 1,5 mm (bez modelu), 5570-01/-02 = wyk. 5/6; skrzynka napędu odłącznika, 6116, 4770; przekroje AFL/LPN z ELPAR.

**Remanent względem katalogu (5.12, `INWENTARYZACJA.md`):** korki 6531 na końcach rur (rury 6001 otwarte), 4140-2 i 7010-2 tylko jako -01, uszynienia indywidualne słupów do szyny 0861–0868, połączenia elektryczne szyn 0841–0851, sieć nad rozjazdem krzyżowym 0081–0089, głowice ze studzienką 1361–1365, fundamenty 1421–1499, słupy kratowe trójkątne 1603/1607/1608, karty do weryfikacji (6002/6003 w 071x/079x/100x/101x, 4400 w 108x/111x).

**Czego nie ma:** łuki i opalanie pantografu; dodatkowy przewód jezdny 0565 (5340); złączka 5210; połączenia starej normy (0601: linka przez oczko + zacisk mostkowy); ograniczniki 0331 / 0333, iskiernik J-250, 7510; dźwigary środkowe 3011–3014, bramki > 34,9 m, stare bramki; nietypowe z terenu; ręczne składanie wysięgników; tereny górnicze; dobowa temperatura, zerwanie kotwienia, awarie w obwodzie.

## Co będzie (kolejność prac)

1. Przegląd w exe zaległych zmian i poprawki po uwagach Jana.
2. Drobnica: połączenia prądowe 6601 / 6605 podpięte (4.12, linka 9815-9 L185 Ø21,2), zostaje 9861-1; 6410-05 w V kotwienia środkowego podpięty (4.12); lina kotwienia 3 cm niżej; przegląd kart drobnicy; do 0568 trzeba zrobić 6421.
3. Zaległe: presety regulacji, łuki i opalanie pantografu, 4750, punkty `guy_N`.
4. Zasilanie: odłączniki 0661–0677 z zamocowaniami i połączeniami, odłączniki między łańcuchami, wzmacniające jako gałęzie, awarie, podgląd sekcji, wyłączanie prądu odłącznikiem po wyjściu z kabiny.
5. Edytor: panel konstrukcji wsporczych, obrazki, ręczne składanie wysięgników, nietypowe z terenu, skróty kotwień.
6. Bramki: 1905–1907, 3011–3014, stare bramki.
7. Zespoły specjalne: 0565, 0331 / 0333, J-250, 7510.
8. Stara norma: 0601, ESN 2130, 150x/160x, mocowania kotwień wyk. 1–3.
9. Tereny górnicze (po modelach).
10. Przed merge do mastera: czyszczenie imion i ścieżek, `weatherwind` domyślnie wyłączony, decyzja o notatkach, paczka wydania bez punktów.

Po sieci: linie WN / SN / nN.

## Modele

Pełna tabela brakujących modeli (★ = blokuje kod / widać z kabiny) jest w dokumencie; skrót:
9861-1, 6421, 5640-1, 6313-3, 4970-1, 6316-9, 6306, 4590, ★ odłącznik 7420 z 7200 i 4820, ★ 4750, ★ 7460 + 4790,
ONS-1 (7470, 4811, 4780, 6861), J-250 (7350-1, 6333-2, 5680-1, 6351), 7510, 7030, 2063 / 2066, 5630 + taśma, ★ słupy 1601/1602/1604/1605,
150x/160x + ŻK/STŻ, ETG z mocowaniami, fundamenty 1314/1315 i 1311-02…04, dźwigary 3011–3014 i konsole, stare bramki, 4570 do 190x, 4580,
nadstawki, We1b/c, We2b/c, We3b/c, We9c, We10a–f, „400”, zacisk mostkowy (0601), tekstura `odlaczniki_*`. Już są (Jan 4.12): przekładka 6411-01 (od 25.10), atlas `siec` w 4 wariantach zużycia, izolatory 7110-cro / 7120-cro (działają, zostają).

Nie robimy: 6303-7 (Jan 4.12: za mała, nie widać - zostaje lina wzdłuż liny nośnej ze złączkami 5270).

Jest, ale niepodpięte: 5340-01/02 (0565), 5210-01, 5270-05/06, 6309-02/03, 7040-cro.

## Gdzie co leży

| Co | Gdzie |
| --- | --- |
| Kod | `world/catenary_*.cpp/.h`, `application/editormodecatenary.*` |
| Dane | `data/traction_*.txt` (repo: `tests/catenary/data/`), u Jana `G:\Maszyna2510\data` |
| Modele | `G:\Maszyna2510\models\siec_trakcyjna\components`, `slupy`, `lpn`, `bramki`, `dzwigary`, `zwisy`, `polbramki`; Blender `E:\MaszynaProjekty\Siec\Nowe` |
| SVN z danymi gry | `E:\pctga` |
| Katalogi | `E:\SYF\INNE\PDF\Katalog ESN`: Kolprojekt 2003 = `z- KATALOG 1..6 -z.pdf` (tom 3 wysięgniki, tom 5 części), stary 1973 = `kolprojekt1..3.pdf`, Kolprojekt 2010, uzupełnienia 1–3, KUCA, Głowacki |
| Notatki | `tests/catenary/`: PRZEKAZANIE, ZADANIA, MODELE, KONCEPCJA, KONCEPCJA_EDYTOR, KOTWIENIA, BRAMKI, ZASILANIE, SKLADANIE_RECZNE, ROZSZERZANIE, KATALOG_ESN, GLOWACKI, IET107 |
| Testy | `tests/catenary/build.sh`, argument `tests/catenary/data/` |

Zasady pracy: ten dokument aktualizować najpóźniej przy każdym przekazaniu na nowy czat (razem z kopią STAN.md), a najlepiej od razu po każdej zmianie; pytać zamiast zakładać, ale zastosowanie części czytać z kart; mało małych commitów, notatki razem z kodem; kolory w hex; bez podglądów graficznych bez prośby; zapis na dysk Jana sprawdzony po zapisie.
