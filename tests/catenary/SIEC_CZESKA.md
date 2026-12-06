# Sieć czeska / słowacka („S” 25 kV 50 Hz, „J” 3 kV)

NA PÓŹNIEJ (Jan 2026-12-06: „zrobimy, ale nie teraz”) - najpierw polska.

- Katalog części EŽ Praha, za darmo, karty zwymiarowane (do modelowania skryptem w Blenderze): https://katalogy.elzel.cz/KatalogDraha/cs/soucasti/default/234
  (grupy A-Z w menu, karta: .../soucast-detail/default/<numer>). Przydatne: słupy rurowe T / TS 168-324 (Z11-Z26), ceownikowe DS 12 / 14 / 16
  (Z32-Z36), betonowe PS (Z2-Z6); mocowanie wysięgnika V22, V23, listwy V1-V9; izolatory 25 kV D10-D13 (D10/II: 8105), D15-D20; osprzęt rur
  V31, V35 (5546), V39, V50, V61, V91; wysięg pomocniczy T57; kotwienia N, F; odłączniki A; ograniczniki H.
- Ulotka „J i S”: https://www.elzel.cz/wp-content/uploads/2020/01/Trakcni_vedeni_JaS.pdf. S główna: lina Bz 50 mm2 10 kN, jeden przewód
  Cu 100 mm2 10 kN, Y Bz 50 12 m, 160 km/h; S boczna: Bz 50 8 kN, Cu 80 8 kN, bez Y, 80 km/h; S260: Bz 50 13 kN, Cu 120 15 kN, Y 16 m.
  J główna: Cu 120 15 kN, Cu 150 15 kN, Y 12 m; J boczna: Bz 50 10 kN, Cu 100 10 kN. Rozpiętości i wysokości konstrukcyjnej tam nie ma.
- Karty montażowe (Sestavy TV: FS1 wysięgniki, FS2 bramki, FS5 kotwienia...) tylko za umową na firmę: https://www.elzel.cz/sestavy/ - układ
  wysięgnika ze zdjęć, długości rur z solvera. Początek: słup TS 219 z wysięgnikiem na prostą, 10-12 części.
- 25 kV w exe: izolatory -25 są tylko na wysięgnikach; `regen_limit 3900` w traction_power.txt blokowałby rekuperację; prądu zmiennego pojazdy
  nie znają (częstotliwość zasilacza nieużywana, MaxVoltage w fiz). Niemcy: rysunki Ebs niepubliczne.
