# IVS – Projekt 1: Testovanie softvéru

Riešenie 1. projektu z predmetu IVS (Praktické aspekty vývoja softvéru) na FIT VUT.

## Obsah úlohy
Cieľom projektu bolo osvojiť si metodiky testovania softvéru pomocou frameworku **GoogleTest**.
- **Black Box Testing** – testovanie knižnice pre Red-Black Tree (neznáma implementácia) na základe špecifikácie.
- **White Box Testing** – testovanie Hash Table (známa implementácia) so zameraním na pokrytie kódu a okrajové prípady.
- **Test Driven Development (TDD)** – implementácia neorientovaného grafu na základe vopred pripravených testov.

Projekt bol vytvorený výlučne na vzdelávacie účely.

## Použité nástroje
- **Jazyk:** C++
- **Framework:** GoogleTest (GTest)
- **Build systém:** CMake
- **Analýza pokrytia:** GCOV / LCOV

## Hodnotenie
- Celkom: **15.4 / 18**

### Rozpis bodov a spätná väzba:
- **Black Box Testing:** 5.5 / 6
  - *Chyba:* Nedostatočne otestovaný `Insert` (návratová hodnota) pre prázdny aj neprázdny strom.
- **White Box Testing:** 5.4 / 6
  - *Chyba:* Nedostatočná kontrola realokácie a `used size` po operácii `pop`.
- **Test Driven Development:** 4.5 / 6
  - *Chyba:* Únik pamäti (Memory leak).

---

<details>
<summary><b>Zobraziť kompletné zadanie</b></summary>

### Úvod
Cieľom projektu je prakticky si vyskúšať typické úlohy spojené s testovaním softvéru pomocou tzv. unit testov.

### Časti projektu

#### 1. Black Box Testing (6 b)
Cieľom je otestovať operácie nad neznámou implementáciou **Red-Black Tree** (binárny strom).
- **Zadanie:** Implementovať testy pre `Insert`, `Find`, `Delete` a overenie 3 základných axiómov RB stromu.
- **Súbory:** `black_box_tests.cpp`, `red_black_tree.h`, `black_box_lib.a`

#### 2. White Box Testing (6 b)
Cieľom je otestovať operácie nad **hašovacou tabuľkou** (Hash Table) so známou implementáciou.
- **Zadanie:** Dosiahnuť vysoké pokrytie kódu (code coverage) a otestovať riešenie kolízií.
- **Súbory:** `white_box_tests.cpp`, `white_box_code.cpp`, `white_box_code.h`

#### 3. Test Driven Development (6 b)
Cieľom je implementovať **neorientovaný graf** tak, aby prešiel dodanými testami.
- **Zadanie:** Implementovať triedy `Graph` a `Node` (reprezentácia zoznamom susedov alebo maticou).
- **Požiadavka:** Kód nesmie mať memory leaky.
- **Súbory:** `tdd_code.cpp`, `tdd_code.h`, `tdd_tests.cpp`

### Preklad a spustenie

Projekt využíva **CMake**. Preklad a spustenie testov:

```bash
# Vytvorenie build súborov
mkdir build
cd build
cmake ..

# Preklad
make

# Spustenie testov
./black_box_test
./white_box_test
./tdd_test

# Alebo spustenie všetkých testov naraz
ctest -C Debug
