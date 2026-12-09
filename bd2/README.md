# Oyutnii dungiin sistem (Golch dun / GPA)

APL121 Algoritm, programmchlaliin hel — Bie daalt 2
Oyutan: B.Tuguldur (B26FA1331)

## Sedev songolt

Sedev: **9. Golch dun (GPA) → Oyutnii dungiin sistem** (shine sedev).

Bie daalt 1-d **#20 "Uvliin tulsh"** sedev hiisen. Bie daalt 2-t shine sedev songoson shaltgaan:
oyutan bur olon talbartai (ID, ner, hicheel, kredit, onoo) bodit burtgel bogood, hadgalah,
ID/nereer haih, golchoor eremblekh hereglee bodit baidag. Ooroo oyutan tul ene asuudal
nadad oilgomjtoi, golchoo ooroo bodoj shalgah bolomjtoi.

## Shiidekh asuudal

Oyutnuudiin hicheel, kredit, onoog burtgej, oyutan burii golch dung (4.0 shkal) avtomataar
bodno. Golchoor eremblekh, ID bolon nereer haih, dungiin huudas hevleh bolomjtoi.
Ogogdol `data/students.txt` failad hadgalagdah tul programmiig haagaad dahin neehed medeelel
hevee baina.

Dun → bal hurvuuleg: 96+ A 4.0, 91 A- 3.7, 88 B+ 3.3, 84 B 3.0, 80 B- 2.7, 77 C+ 2.3,
74 C 2.0, 70 C- 1.7, 67 D+ 1.3, 60 D 1.0, 60-aas doosh F 0.0.
Golch = Σ(bal × kredit) / Σ kredit.

## Ajilluulah

```bash
cd bd2
gcc main.c -o gpa
./gpa            # Windows: gpa.exe
```

`bd2/` havtas dotroos ajilluulna (`data/students.txt` haritsangui zamaar neegdene).

## Jishee garalt

```
5 oyutnii medeelel achaallaa.

===== OYUTNII DUNGIIN SISTEM =====
 1. Oyutan nemeh
 2. Oyutand hicheel nemeh
 3. Buh oyutniig harah
 4. ID-aar haih
 5. Nereer haih
 6. Golchoor eremblekh
 7. Dungiin huudas hevleh
 8. Oyutan ustgah
 0. Garah
Songolt: 7
Oyutnii ID: B26FA1002

---------- DUNGIIN HUUDAS ----------
ID: B26FA1002   Ner: Saruul Ganbold

Hicheel                   Kredit   Onoo   Dun   Bal
Algoritm                       3   97.0     A   4.0
Matematik                      3   94.0    A-   3.7
Angli hel                      2   90.0    B+   3.3

Niit kredit: 8   GOLCH: 3.71
```

## 9 tehnikiin shaardlaga ↔ funkts

| № | Shaardlaga | Haana baigaa |
|---|------------|--------------|
| 1 | struct ba struct-iin massiv | `Course`, `Student` struct; `Student list[MAX_STUDENTS]` (main), `Course courses[MAX_COURSES]` (Student dotor) |
| 2 | 5+ funkts, prototiptei; main < 40 mor | 20+ funkts, prototipuud failiin ehend; `main` 32 mor |
| 3 | switch + davtalttai tses, "Garah" hurtel | `main` dahi `do { ... switch (choice) ... } while (choice != 0)`; `printMenu` |
| 4 | string.h-iin 2+ funkts | `strcmp` (`findById`), `strcpy`, `strlen`, `strcspn`, `strchr` (`readLine`), `strstr` (`searchByName`) |
| 5 | Hailt ba eremblelt | `findById`, `searchById` (ID), `searchByName` (neriin heseg); `sortByGpa` (golchoor, bubble sort) |
| 6 | Rekursiv funkts | `sumPoints` — (bal × kredit)-iin niilberiig rekursivaar bodno |
| 7 | Zaagchaar damjuulj oorchloh | `addStudent(Student *list, int *count)`, `deleteStudent(..., int *count)`, `addCourse`, `sortByGpa(Student *list, ...)`, `loadData(..., int *count)` |
| 8 | Fail: ehlehed achaallah, garahad hadgalah | `loadData` (`fopen`, `fscanf`), `saveData` (`fopen`, `fprintf`); garahad bolon oorchlolt bolgonii daraa hadgalna |
| 9 | Buruu oroltod unahgui | `readLine`, `readInt`, `readFloat` — useg, muj hetersen too, hooson, hetsuu urt, pipe (\|) temdegt, EOF-g shalgana; `loadData` evderhii failiig ilruulne |

## Failiin butets

```
bd2/
├── main.c          programm
├── design.fprg     Flowgorithm: undsen tses + SortByGpa, FindById
├── design.png      Flowgorithm: Main (undsen tses) blok schem
├── design_sort.png Flowgorithm: SortByGpa blok schem
├── tests.md        8 test
├── data/
│   └── students.txt   jishee ogogdol (mor bur: ID|Ner|hicheeliinToo|ner|kredit|onoo|...)
├── README.md
└── AI_LOG.md
```

## Bichleg

Bichliin holboos: (daraa doloo honogt nemne)
