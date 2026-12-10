# Laborator Software Test

Acest proiect conține scenarii de test pentru functia `nivel_10_proces`,
implementată în `nivel_10.c`. Testele sunt scrise în C++ cu GoogleTest și
verifică atât comportamentul funcției publice, cât și al functiilor interne
folosite de aceasta.

## Structura proiectului

- `nivel_10.c` - implementarea initială care trebuie testată.
- `test.cpp` - testele GoogleTest și stub-ul pentru functia externa `log`.
- `Requirements` - cerintele R01-R17 folosite pentru proiectarea testelor.
- `README.md` - descrierea proiectului și instructiunile de rulare.

## Ce testează proiectul

Testele acoperă:

- valorile limita pentru `n`: negativ, zero și unu;
- tablouri nule și tablouri cu mai multe elemente;
- limitarea valorilor la pragul `80`;
- tratarea valorilor negative ca `0`;
- parcurgerea corectă a indicilor;
- apelurile functiei externe `log`;
- trunchierea rezultatului întreg.

Pentru a verifica apelurile `log` fără a modifica implementarea sursă,
`test.cpp` înlocuiește functia externa cu un stub. Stub-ul păstrează valorile
transmise în cadrul unui vector, iar fixture-ul golește acest vector înaintea
fiecărui test.

## Rulare în Visual Studio

1. Deschide proiectul în Visual Studio.
2. Adaugă GoogleTest în proiect (de exemplu, folosind pachetul NuGet
   `Microsoft.googletest.v140.windesktop.msvcstl.static.rt-dyn`).
3. Asigură-te că `test.cpp` este inclus în proiectul de test.
4. Compilează proiectul.
5. Deschide **Test Explorer** și rulează toate testele.

Fișierul `test.cpp` include `pch.h`, deci proiectul trebuie configurat ca un
proiect GoogleTest cu precompiled header activat, sau `pch.h` trebuie
înlocuit cu header-ele necesare în configurația ta.

## Rezultatul asteptat

Testele sunt proiectate pentru a evidenția defecte din implementarea initială.
În prezent, cazul `n == 1` este problematic: `nivel_10_proces` calculează
`suma / (n - 1)`, ceea ce produce o împărțire la zero. Testul
`Proces_UnElement_ReturneazaElementul` este asteptat să găsească această
problemă.

O versiune corectată ar trebui să trateze separat cazul `n == 1` și să
calculeze media numai pentru `n > 1`.

## Tehnici de testare folosite

- analiză de echivalenta;
- testarea valorilor limita;
- testarea deciziilor și a ramurilor;
- testarea erorilor de tip "error guessing";
- verificarea apelurilor unei dependente externe prin stub.
