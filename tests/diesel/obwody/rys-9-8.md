# Rys. 9-8. Obwód sterowania styczników silników wentylatorów i sprężarki powietrza (ST43)

Źródło: DTR „Lokomotywy spalinowe serii ST43”, cz. 2, s. 250 (rysunek, `rys-9-8.png`) i 251 (opis 9.9.2,
`9-9-2-styczniki-sprezarki.png`); dane styczników EP: cz. 1, s. 155 (PDF s. 157).

To pierwszy obwód do przepisania elektryki Rumuna ze schematów. Oznaczenia:
- **[pewne]** przeczytane wprost z rysunku albo z opisu;
- **[do sprawdzenia]** odczyt niepewny, do potwierdzenia z użytkownikiem albo z innym rysunkiem.

## Zasilanie

- Bateria akumulatorów 144 V: plus przewodem **515**, minus przewodem **50** (szczegóły na rys. 9-2). [pewne]
- **150**: wyłącznik samoczynny obwodów sterowania 25 A, z 515 na przewód **20**. [pewne]
- Przewód **20** zasila wyłączniki 45b i 45c w obu kabinach. Przewód **21** zasila 45a. [do sprawdzenia: przewód 21 wychodzi
  ze styków 1–2 stycznika 73b, czyli sterowanie rozrządem odcina brak powietrza sterowniczego]

## Elementy (legenda rysunku)

| oznaczenie | co to jest | gdzie | styki na rysunku (litery przy 88.1, 88/2 i 94 odczytane przybliżenie) |
|---|---|---|---|
| 6.1 | stycznik rozruchowy | szafa | h–g (bierny) w obwodzie cewki 94 |
| 41a | nastawnik jazdy (poz. 0, 1, 2 … 24) | każda kabina | k, g, h, i |
| 45a | wyłącznik obwodu rozrządu (Zał./Wył.) | każda kabina | a–f; dalej rys. 10-1, przewód 48 |
| 45b | przełącznik sprężarki S / O / R (samoczynnie / wyłączona / ręcznie) | każda kabina | a–d; przewody 32, 33 |
| 45c | wyłącznik wentylatorów silników trakcyjnych (Zał./Wył.) | każda kabina | a–f; przewody 56 (kabina B) / 55 (kabina A), 25 |
| 53 | stycznik pomocniczy PRACA – WYŁĄCZENIE | | ao–am na przewodzie 48 |
| 65 | przełącznik trakcyjny TRAKCJA – WYŁĄCZENIE – PRÓBA | | ae–af |
| 66 | gniazdo sprzęgu sterowania wielokrotnego | oba czoła | przewody 25, 26, 34, 33, 48, 10, 50 |
| 73 | wyłącznik ciśnieniowy: wyłącza, gdy ciśnienie w przewodach sterowniczych spadnie poniżej 3,7 kG/cm² | | 3–4 w obwodzie +24 V (440a → 440b), rys. 9-2 |
| 73a | kondensator zwieracza | | |
| 73b | stycznik wyłączający minimalnego ciśnienia powietrza | | cewka u–v, styki 1–2, 3–4, 5–6, 7–8 |
| 75 | zwieracz przekaźnika | | |
| 87 | regulator pracy sprężarki | | 33–32 |
| 88.1 | stycznik pracy szeregowej wentylatorów silników trakcyjnych | szafa | cewka P–k, styki m–l, o–n, g–s, a–b, c–d |
| 88/2 | stycznik pracy równoległej wentylatorów silników trakcyjnych | szafa | cewka i–s / k, styki m–l, q–s, o–n, a–b |
| 94 | stycznik silnika sprężarki | szafa | cewka i–k, styki m–l, a–b |
| 100 (×2) | wyłącznik ciśnieniowy wentylacji silników trakcyjnych (po jednym na wentylator) | kanały | szeregowo, przewody 114, 48a |
| 101.1 | lampka sygnalizacyjna wentylacji silników trakcyjnych | każda kabina | między przewodami 10 i 50 |
| 121 | przełącznik wentylatorów silników trakcyjnych LATO – ZIMA | | e–f, c–d, a–b |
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

## Wentylatory silników trakcyjnych [do sprawdzenia, logika do rozczytania]

Pewne:
- W każdej kabinie jest wyłącznik **45c**, jeden na oba wentylatory, zasilany z przewodu 20.
- Wentylatory to silniki elektryczne. Pracują szeregowo (stycznik **88.1**) albo równolegle (stycznik **88/2**), czyli w dwóch
  prędkościach.
- Jest przełącznik **121 LATO – ZIMA**.
- W kanałach są dwa wyłączniki ciśnieniowe **100**, po jednym na wentylator, a w każdej kabinie lampka **101.1**.

Do rozczytania:
- Z 45c prąd idzie przewodem 56 (kabina B) albo 55 (kabina A) na styki k–g nastawnika **41a** (kolumny „1 0”) i przewodem 25
  na gniazdo 66. Któremu położeniu nastawnika odpowiadają te styki?
- Co dokładnie zmienia 121: czy ZIMA daje stale pracę szeregową (wolniej), a LATO równoległą? Czy wybór zależy też od nastawnika
  (np. szeregowo na niskich pozycjach, równolegle na wyższych, przewód 90)?
- Lampka 101.1 wisi między przewodami 10 i 50. Przewód 10 sterują wyłączniki ciśnieniowe 100 (przewody 114, 48a) i styki 88.1
  / 88/2. Lampka świeci, gdy któryś wentylator nie daje ciśnienia? Czy tylko wtedy, gdy 45c jest załączony?
- Do czego są tu styki 53 (ao–am) i 65 (ae–af) na przewodzie 48 / 26?

## Co jest w MaSzynie (gałąź `diesel-fizyka`, stan na 2026-12-12)

- `Switches: MotorBlowers=Common`: przełącznik wentylatorów w kabinie załącza oba (45c).
- `i-motorblowersoff:`: lampka świeci, gdy któryś wentylator nie pracuje (101.1, uproszczone).
- Wentylatory w .fiz mają `MotorBlowersSpeed=1`, czyli kręcą się razem z dieslem. Według rysunku mają własne silniki
  elektryczne w dwóch prędkościach, więc to do zmiany.
- Sprężarka: brak 45b S/O/R, brak blokady przez 6.1, brak zasilania z baterii przy stojącym dieslu.
- Styczniki rozruchowe: brak wymogu powietrza 5–6 kG/cm² do rozruchu i 73/73b przy 3,7 kG/cm².
