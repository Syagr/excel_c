# C++ script: otsinka efektyvnosti

Tsia papka povnistiu okrema vid inshykh failiv proektu.

Programa napysana po blok-skhemi "Otsinka efektyvnosti".
Vona vvodit pochatkovi dani, rakhuie pokaznyky, pereviriaie umovu `Wi >= 1`
i zapysuie rezultat u tekstovyi fail `archive_result.txt`.

## Struktura papky

```text
clean_diagram_script/
main.cpp            - osnovnyi C++ kod
build.bat           - zbirka prohramy cherez Visual Studio Build Tools
efficiency.exe      - zibrana programa pislia build.bat
input_example.txt   - pryklad vkhidnykh danykh
archive_result.txt  - arkhiv rezultativ pislia zapuskiv
README.md           - poiasnennia
```

## Yak zapustyty

Vidkryty PowerShell i vykonaty:

```powershell
cd "C:\It\projects\New folder\clean_diagram_script"
.\build.bat
.\efficiency.exe
```

Vazhlyvo: u PowerShell prohramu z potochnoi papky treba zapuskaty tak:

```powershell
.\efficiency.exe
```

a ne tak:

```powershell
efficiency.exe
```

## Yak programa povtoriuie blok-skhemu

Programa pratsiuie tak:

1. Pochatok.
2. Vvedennia `W*` ta pochatkovykh koefitsiientiv.
3. Rozrakhunok `K_efn`.
4. Rozrakhunok `C_poz_ttp`.
5. Rozrakhunok pokaznyka `Wi`.
6. Perevirka `Wi >= 1`.
7. Yakshcho `Tak`, programa pyshe, shcho `VNP vidpovidae vymogam`.
8. Yakshcho `Ni`, programa pyshe, shcho potribne udoskonalennia.
9. Rezultat dodaietsia v `archive_result.txt`.
10. Kinets.

## Vkhidni dani

Programa prosyt vvesty taki znachennia:

```text
W*
V1
K_rn
V2
K_tp
B_ttp
B_sp
C_zvo_ttp
C_moy_ttp
C_b_ttp
```

Usi znachennia povynni buty dodatni. `0`, vid'iemni chysla abo tekst programa
ne pryimaie i prosyt povtoryty vvid.

## Formuly

Pershyi rozrakhunok:

```text
K_efn = V1 * K_rn + V2 * K_tp
```

Druhyi rozrakhunok:

```text
C_poz_ttp = B_ttp * B_sp * C_zvo_ttp + (C_moy_ttp + C_b_ttp)
```

Holovnyi pokaznyk:

```text
Wi = (K_efn + C_poz_ttp) / W*
```

Umova:

```text
Wi >= 1
```

Yakshcho `Wi >= 1`, to VNP vidpovidae vymogam.
Yakshcho `Wi < 1`, to potribne udoskonalennia.

## Poiasnennia po kodu

Fail `main.cpp` pochynaietsia z pidkliuchennia bibliotek:

```cpp
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
```

Vony potribni dlia vvodu/vyvodu, roboty z failom, formatuvannia chysel
i perevirky pomylok pid chas vvodu.

`InputData` zberigaie vsi dani, yaki vvodit korystuvach:

```cpp
struct InputData {
    double wRequired;
    double v1;
    double kRn;
    double v2;
    double kTp;
    double bTtp;
    double bSp;
    double cZvoTtp;
    double cMoyTtp;
    double cBTtp;
};
```

`Result` zberigaie rezultaty rozrakhunkiv:

```cpp
struct Result {
    double kEfn;
    double cPozTtp;
    double wi;
    bool meetsRequirements;
};
```

Funktsiia `readPositiveNumber()` vidpovidaie za vvid chysel.
Vona ne dozvoliaie vvesty `0`, vid'iemne chyslo abo tekst:

```cpp
if (cin && value > 0.0) {
    return value;
}
```

Yakshcho znachennia nekorektne, programa pyshe:

```text
Pomylka: vvedit dodatne chyslo.
```

Funktsiia `readInputData()` poslidovno zbyraie vsi znachennia z klaviatury.

Funktsiia `calculateKEfn()` rakhuie `K_efn`:

```cpp
double calculateKEfn(const InputData& data) {
    return data.v1 * data.kRn + data.v2 * data.kTp;
}
```

Funktsiia `calculateCPozTtp()` rakhuie `C_poz_ttp`:

```cpp
double calculateCPozTtp(const InputData& data) {
    return data.bTtp * data.bSp * data.cZvoTtp + (data.cMoyTtp + data.cBTtp);
}
```

Funktsiia `evaluateEfficiency()` rakhuie `Wi` i pereviriaie umovu:

```cpp
result.wi = (result.kEfn + result.cPozTtp) / data.wRequired;
result.meetsRequirements = result.wi >= 1.0;
```

Funktsiia `printResult()` vyvodyt rezultat na ekran:

```text
K_efn
C_poz_ttp
Wi
```

Pislia tsoho vona pokazhuie odnu z dvokh hilok:

```text
Tak: Wi >= 1
VNP vidpovidae vymogam.
```

abo:

```text
Ni: Wi < 1
VNP ne vidpovidae vymogam.
```

Funktsiia `saveArchive()` zapysuie rezultat u fail:

```cpp
ofstream file("archive_result.txt", ios::app);
```

`ios::app` oznachaie, shcho novyi rezultat dodaietsia v kinets failu,
a stari rezultaty ne vydaliaiutsia.

## Yak pratsiuie archive_result.txt

Pislia kozhnoho zapusku programa dodaie v `archive_result.txt` novyi blok:

```text
=== Otsinka efektyvnosti ===
W*=100.000
K_efn=2.000
C_poz_ttp=3.000
Wi=0.050
Vysnovok=Potribne udoskonalennia
```

Rozshyfrovka:

```text
W*         - minimalne potribne znachennia
K_efn      - pershyi rozrakhovanyi pokaznyk
C_poz_ttp  - druhyi rozrakhovanyi pokaznyk
Wi         - pidsumkovyi pokaznyk efektyvnosti
Vysnovok   - rezultat perevirky
```

## Pryklad pozytyvnoho rezultatu

Yakshcho vvesty:

```text
W* = 1
V1 = 1
K_rn = 1
V2 = 1
K_tp = 1
B_ttp = 1
B_sp = 1
C_zvo_ttp = 1
C_moy_ttp = 1
C_b_ttp = 1
```

To:

```text
K_efn = 1 * 1 + 1 * 1 = 2
C_poz_ttp = 1 * 1 * 1 + (1 + 1) = 3
Wi = (2 + 3) / 1 = 5
```

Bo `Wi = 5 >= 1`, rezultat:

```text
VNP vidpovidae vymogam
```

## Pryklad nehatyvnoho rezultatu

Yakshcho vvesty:

```text
W* = 100
V1 = 1
K_rn = 1
V2 = 1
K_tp = 1
B_ttp = 1
B_sp = 1
C_zvo_ttp = 1
C_moy_ttp = 1
C_b_ttp = 1
```

To:

```text
K_efn = 2
C_poz_ttp = 3
Wi = (2 + 3) / 100 = 0.050
```

Bo `Wi < 1`, rezultat:

```text
Potribne udoskonalennia
```
