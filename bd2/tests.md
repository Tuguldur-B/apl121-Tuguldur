# Testuud

Ajilluulsan: `gcc main.c -o gpa`, `data/students.txt`-d 5 jishee oyutantai ehelsen.
Testuudiig daraallaar ni ajilluulsan (umnuh testiin hadgalsan ogogdol daraagiinh ruu orno).

| № | Test | Orolt | Huleegdej bui ur dun | Bodit ur dun | Tolov |
|---|------|-------|----------------------|--------------|-------|
| 1 | Buh oyutniig harah | `3`, `0` | 5 oyutan, golchtoi husnegt | 5 mor; B26FA1001 golch 3.09, B26FA1002 3.71 ... | ✅ |
| 2 | Oyutan nemeh | `1`, `B26FA1006`, `Tuguldur Bayarsaikhan`, `2`, `Algoritm` `3` `93`, `Taekwondo` `1` `100`, `0` | "Oyutan nemegdlee", golch (3.7·3 + 4.0·1)/4 = 3.78 | `Oyutan nemegdlee. Golch: 3.78` | ✅ |
| 3 | **Hadgalaad dahin neeh** + ID-aar haih | Programmiig haagaad dahin ajilluulah, `4`, `B26FA1006` | "6 oyutnii medeelel achaallaa", oyutan oldono | `6 oyutnii medeelel achaallaa.` → `B26FA1006 Tuguldur Bayarsaikhan 2 4 3.78` | ✅ |
| 4 | **Hailtad oldohgui** | `4`, `XXXX`; `5`, `Zaya` | "oldsongui" medegdel, programm urgeljilne | `'XXXX' ID-tai oyutan oldsongui.` / `'Zaya' nertei oyutan oldsongui.` | ✅ |
| 5 | **Buruu orolt** | Tses: `abc`, `12`; hicheeliin too: `hoyor`, `-1`; kredit `9`; onoo `150`, `abc` | Unahgui, dahin asuuna | `Buruu orolt! Buhel too oruulna uu.` / `0-8 hoorondoh too oruulna uu.` / `1-6 ...` / `0-100 ...`; zov utgaar urgeljilne | ✅ |
| 6 | Golchoor eremblekh | `6` | Golch ihees baga ruu | 3.78, 3.71, 3.23, 3.09, 2.70, 1.35, 0.50 | ✅ |
| 7 | Dungiin huudas | `7`, `B26FA1002` | Hicheel bur useg dun, bal; golch 3.71 | A 4.0 / A- 3.7 / B+ 3.3; `Niit kredit: 8 GOLCH: 3.71` | ✅ |
| 8 | Nereer haih (heseg) | `5`, `Bat` | "Bat" orson 2 oyutan | Bat-Erdene Dorj, Enkhjin Bat; `Niit 2 oyutan oldloo.` | ✅ |
| 9 | Ustgah | `8`, `B26FA1007`, `1`, `3` | Oyutan jagsaaltaas alga bolno | `Ustgagdlaa.`, jagsaaltad 6 oyutan | ✅ |
| 10 | Ogogdliin fail/havtas baihgui | `data/` havtasgui gazar ajilluulah | Unahgui, hooson burtgeleer ehelne, anhaaruulga | `'data/students.txt' fail oldsongui, hooson burtgeleer ehelne.` | ✅ |
| 11 | Evderhii ogogdliin fail | Hicheeliin too buruu mor | Unahgui, anhaaruulna | `Anhaar: failiin 1-r mor buruu, tuunees hoish unshsangui.` | ✅ |
