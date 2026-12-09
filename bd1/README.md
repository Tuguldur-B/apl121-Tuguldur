# APL121 · Bie daalt #1 — Code Quest

**Sedev #20: Uvliin tulsh**
Oyutan: Tuguldur (B26FA1331, 1-132)

Ger horoolliin ail uvul udur buriin heden shuudai saijruulsan tulsh tuleh, 7 honogt bolon sard heden tugrug zartsuulahiig agaariin hemees hamaaruulan tootsoolno. Mun hamgiin ikh zartsuulsan udriig olj, hemnelttiin zuvlumj ugnu.

## Minii togtoosan duremuud

**1. Hereglee tuvshin (5 hanatai gert udurt hereglekh shuudai):**

| Hem (°C) | Tuvshin | Shuudai/udur |
|---|---|---|
| 0 ba tuunees deesh | Baga | 0.5 |
| -10 … -1 | Dund | 1.0 |
| -20 … -11 | Ikh | 1.5 |
| -30 … -21 | Mash ikh | 2.0 |
| -31-ees doosh | Ontsgoi | 2.5 |

**2. Geriin hemjeenii koeffitsient:** 4 hana ×0.8, 5 hana ×1.0, 6 hana ×1.2, 8 hana ×1.5

**3. Tootsoo:**
- Udriin shuudai = tuvshnii shuudai × koeffitsient
- Udriin zardal = udriin shuudai × neg shuudainii une
- Sariin barimjaa zardal = 7 honogiin zardal / 7 × 30

**4. Hemnelttiin zuvlumj (7 honogiin niit shuudaigaar):** 12-oos deesh bol "mash ikh", 7–12 bol "dundaj", 7-oos baga bol "baga".

**5. Oroltiin hyazgaar (buruu bol do-while-aar dahin asuuna):**
- Shuudainii une: 1000–20000 tugrug
- Haniin too: zuvhun 4, 5, 6, 8
- Hem: -50 … 15 °C

## Failuud

| Fail | Aguulga |
|---|---|
| `quest.fprg` | Flowgorithm blok schem (Main, FindMaxDay, PrintAdvice) |
| `flowchart.png` | Blok schemiin zurag |
| `pseudocode.md` | Pseudokod |
| `main.c` | C programm |
| `tests.md` | 5 test |

## Ajilluulah

```bash
gcc main.c -o quest
./quest          # Windows deer: quest.exe
```

## Jishee garalt

Orolt: une 4000, 5 hana, hem -15, -22, -8, -31, -18, -5, 2

```
Odor          Hem Tuvshin     Shuudai       Zardal
---------------------------------------------------
Davaa         -15 Ikh            1.50      6000.00
Myagmar       -22 Mash ikh       2.00      8000.00
Lkhagva        -8 Dund           1.00      4000.00
Purev         -31 Ontsgoi        2.50     10000.00
Baasan        -18 Ikh            1.50      6000.00
Byamba         -5 Dund           1.00      4000.00
Nyam            2 Baga           0.50      2000.00
---------------------------------------------------
7 honogiin niit shuudai: 10.00
7 honogiin niit zardal: 40000.00 tugrug
Sariin (30 hon) barimjaa zardal: 171428.57 tugrug
Hamgiin ikh zartsuulsan odor: Purev (-31 C, 10000.00 tugrug)
Zovlomj: Dundaj hereglee. Tulshee boonoor avbal ulam hemnelttei.
```

Programmiin garaltiig latin usgeer bichsen. Ingesneer Windows-iin konsol deer kirill useg evdrehgui, `%-10s` baganuud tegsh garna.

## Zaaval baih 7 element haana baigaa ve

1. Orolt/garalt: `scanf` (une, hana, 7 hem), `printf`-eer ur dun
2. Uildel: `*`, `/`, `+`; logik `&&` (haniin shalgalt), `||` (une, hemiin shalgalt)
3. Nuhtsul: koeffitsient ba hereglee tuvshnii else-if shat
4. Davtalt ba husnegt: 7 mur husnegt, `%-10s %6d %8.2f`
5. Ded algoritm: `FindMaxDay` (utga butsaana), `PrintAdvice` (Call blokoor duudna)
6. Hailt: `FindMaxDay` — davtaltaar hamgiin ikh zardaltai udriig haina
7. Oroltiin shalgalt: 3 do-while

## Tailbar bichleg

Holboos: _(end YouTube Unlisted / OneDrive holboosoo bichne)_
