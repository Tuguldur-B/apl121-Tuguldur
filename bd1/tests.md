# Testuud

Test buriig `quest.fprg` (Flowgorithm) bolon `main.c` (GCC) hoyor deer ijil oroltoor ajilluulsan. Flowgorithm-d baganuud tegsh bish ch utguud ni ijil baina.

| # | Turul | Orolt (une; hana; Davaa…Nyam hem) | Huleegdej bui garalt | C garalt | Flowgorithm garalt |
|---|---|---|---|---|---|
| 1 | Engiin | 4000; 5; -15, -22, -8, -31, -18, -5, 2 | Niit 10.00 shuudai, 40000.00₮, sariin 171428.57₮, hamgiin ikh: Purev (-31 C, 10000.00), "Dundaj hereglee" | Taarsan ✅ | Taarsan ✅ |
| 2 | **Hiliin utga** | 1000 (dood hil); 4; 0, -10, -20, -30, -31, -50, 15 | 0→Baga, -10→Dund, -20→Ikh, -30→Mash ikh, -31→Ontsgoi, -50 ba 15 huleen avna. Niit 8.40, 8400.00₮, sariin 36000.00₮, hamgiin ikh: Baasan (-31 C, 2000.00) | Taarsan ✅ | Taarsan ✅ |
| 3 | **Buruu orolt** | -500 ✗, abc ✗, 4500 ✓; 7 ✗, 6 ✓; -60 ✗, -25; 20 ✗, -12; -3, -28, -35, -40, -19 | Buruu utga burt dahin asuuna. Niit 15.60, 70200.00₮, sariin 300857.14₮, hamgiin ikh: Baasan (-35 C, 13500.00), "Tulsh mash ikh…" | Taarsan ✅ | Taarsan ✅ (abc-g Flowgorithm uuruu huleej avdaggui) |
| 4 | Dulaan 7 honog, deed hil | 20000 (deed hil); 8; 5, 3, 1, 0, 2, 4, 6 | Bugd Baga, 0.75 shuudai. Niit 5.25, 105000.00₮, sariin 450000.00₮, hamgiin ikh: Davaa (5 C, 15000.00), "Hereglee baga" | Taarsan ✅ | Taarsan ✅ |
| 5 | Tentsuu utgatai hailt | 3500; 6; -20 (7 udur) | Bugd Ikh, 1.80 shuudai. Niit 12.60, 44100.00₮, sariin 189000.00₮. Tentsuu ued ehniih ni: Davaa (-20 C, 6300.00) | Taarsan ✅ | Taarsan ✅ |

## Test 1-iin C garalt (jishee)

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
