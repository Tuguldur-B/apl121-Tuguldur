/*
 * APL121 Algoritm, programmchlaliin hel - Bie daalt 2
 * Sedev: Oyutnii dungiin sistem (Golch dun / GPA)
 * Oyutan: B.Tuguldur (B26FA1331)
 *
 * Programm oyutan bolon tuunii hicheeluudiig burtgej, golch dung bodno.
 * Ogogdliig data/students.txt failad hadgalna: programmiig haagaad
 * dahin neehed ogogdol hevee baina.
 *
 * Kompail: gcc main.c -o gpa
 * Ajilluulah: ./gpa   (bd2/ havtas dotroos)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_COURSES  10
#define ID_LEN       12
#define NAME_LEN     40
#define COURSE_LEN   30
#define DATA_FILE    "data/students.txt"

/* Neg hicheel: ner, kredit, onoo (0-100) */
typedef struct {
    char  name[COURSE_LEN];
    int   credit;
    float score;
} Course;

/* Neg oyutan: ID, ner, hicheeluudiin massiv */
typedef struct {
    char   id[ID_LEN];
    char   name[NAME_LEN];
    int    courseCount;
    Course courses[MAX_COURSES];
} Student;

/* ---------- Funktsiin prototipuud ---------- */
void        printMenu(void);
void        readLine(const char *prompt, char *buf, int size);
int         readInt(const char *prompt, int min, int max);
float       readFloat(const char *prompt, float min, float max);
int         gradeIndex(float score);
float       scoreToPoint(float score);
const char *letterGrade(float score);
float       sumPoints(const Course *c, int n);   /* rekursiv */
int         sumCredits(const Course *c, int n);
float       calcGpa(const Student *s);
int         findById(const Student *list, int count, const char *id);
void        printRow(const Student *s);
void        addStudent(Student *list, int *count);
void        addCourse(Student *list, int count);
void        listStudents(const Student *list, int count);
void        searchById(const Student *list, int count);
void        searchByName(const Student *list, int count);
void        sortByGpa(Student *list, int count);
void        printTranscript(const Student *list, int count);
void        deleteStudent(Student *list, int *count);
void        loadData(const char *path, Student *list, int *count);
int         saveData(const char *path, const Student *list, int count);

/* ---------- main ---------- */
int main(void)
{
    static Student list[MAX_STUDENTS];
    int count = 0;
    int choice;

    loadData(DATA_FILE, list, &count);
    printf("%d oyutnii medeelel achaallaa.\n", count);

    do {
        printMenu();
        choice = readInt("Songolt: ", 0, 8);
        switch (choice) {
            case 1: addStudent(list, &count);      break;
            case 2: addCourse(list, count);        break;
            case 3: listStudents(list, count);     break;
            case 4: searchById(list, count);       break;
            case 5: searchByName(list, count);     break;
            case 6: sortByGpa(list, count);        break;
            case 7: printTranscript(list, count);  break;
            case 8: deleteStudent(list, &count);   break;
            case 0: break;
        }
        if (choice == 1 || choice == 2 || choice == 6 || choice == 8)
            saveData(DATA_FILE, list, count);   /* oorchlolt bolgonii daraa */
    } while (choice != 0);

    if (saveData(DATA_FILE, list, count))
        printf("Ogogdol hadgalagdlaa. ");
    printf("Bayartai!\n");
    return 0;
}

/* ---------- Tses ---------- */
void printMenu(void)
{
    printf("\n===== OYUTNII DUNGIIN SISTEM =====\n");
    printf(" 1. Oyutan nemeh\n");
    printf(" 2. Oyutand hicheel nemeh\n");
    printf(" 3. Buh oyutniig harah\n");
    printf(" 4. ID-aar haih\n");
    printf(" 5. Nereer haih\n");
    printf(" 6. Golchoor eremblekh\n");
    printf(" 7. Dungiin huudas hevleh\n");
    printf(" 8. Oyutan ustgah\n");
    printf(" 0. Garah\n");
}

/* ---------- Ayulgui orolt ---------- */

/* Neg mor unshina. Hooson, hetsuu urt, '|' temdegttei bol dahin asuuna. */
void readLine(const char *prompt, char *buf, int size)
{
    char tmp[256];
    int len, c;

    while (1) {
        printf("%s", prompt);
        if (fgets(tmp, sizeof tmp, stdin) == NULL) {
            printf("\nOroltiin togsgol. Programm haagdlaa.\n");
            exit(0);   /* oorchlolt bolgon hadgalagdsan tul ogogdol aldagdahgui */
        }
        if (strchr(tmp, '\n') == NULL)               /* urt moriin uldegdliig hayah */
            while ((c = getchar()) != '\n' && c != EOF) { }
        tmp[strcspn(tmp, "\r\n")] = '\0';

        len = (int)strlen(tmp);
        if (len == 0) {
            printf("  Hooson baij bolohgui.\n");
        } else if (len >= size) {
            printf("  Hetsuu urt baina (%d temdegtees bag).\n", size - 1);
        } else if (strchr(tmp, '|') != NULL) {
            printf("  '|' temdegt hereglej bolohgui.\n");
        } else {
            strcpy(buf, tmp);
            return;
        }
    }
}

/* [min, max] hoorondoh buhel too unshina */
int readInt(const char *prompt, int min, int max)
{
    char buf[64];
    char *end;
    long v;

    while (1) {
        readLine(prompt, buf, sizeof buf);
        v = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end == buf || *end != '\0')
            printf("  Buruu orolt! Buhel too oruulna uu.\n");
        else if (v < min || v > max)
            printf("  %d-%d hoorondoh too oruulna uu.\n", min, max);
        else
            return (int)v;
    }
}

/* [min, max] hoorondoh butarhai too unshina */
float readFloat(const char *prompt, float min, float max)
{
    char buf[64];
    char *end;
    double v;

    while (1) {
        readLine(prompt, buf, sizeof buf);
        v = strtod(buf, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end == buf || *end != '\0' || v != v)    /* v != v: NaN shalgalt */
            printf("  Buruu orolt! Too oruulna uu.\n");
        else if (v < min || v > max)
            printf("  %.0f-%.0f hoorondoh too oruulna uu.\n", min, max);
        else
            return (float)v;
    }
}

/* ---------- Dun, golch ---------- */
static const float MIN_SCORE[] = { 96, 91, 88, 84, 80, 77, 74, 70, 67, 60, 0 };
static const float POINTS[]    = { 4.0f, 3.7f, 3.3f, 3.0f, 2.7f, 2.3f, 2.0f, 1.7f, 1.3f, 1.0f, 0.0f };
static const char *LETTERS[]   = { "A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D+", "D", "F" };

int gradeIndex(float score)
{
    int i = 0;
    while (score < MIN_SCORE[i]) i++;   /* suuliin MIN_SCORE = 0 tul zogsono */
    return i;
}

float scoreToPoint(float score)       { return POINTS[gradeIndex(score)]; }
const char *letterGrade(float score)  { return LETTERS[gradeIndex(score)]; }

/* REKURSIV: n hicheeliin (dungiin onoo * kredit)-iin niilber */
float sumPoints(const Course *c, int n)
{
    if (n <= 0)
        return 0.0f;                                   /* suuri tohioldol */
    return scoreToPoint(c[n - 1].score) * c[n - 1].credit + sumPoints(c, n - 1);
}

int sumCredits(const Course *c, int n)
{
    int i, total = 0;
    for (i = 0; i < n; i++)
        total += c[i].credit;
    return total;
}

float calcGpa(const Student *s)
{
    int credits = sumCredits(s->courses, s->courseCount);
    if (credits == 0)
        return 0.0f;
    return sumPoints(s->courses, s->courseCount) / credits;
}

/* ---------- Haih ---------- */

/* ID-aar haij indeks butsaana, oldohgui bol -1 */
int findById(const Student *list, int count, const char *id)
{
    int i;
    for (i = 0; i < count; i++)
        if (strcmp(list[i].id, id) == 0)
            return i;
    return -1;
}

void printRow(const Student *s)
{
    printf("%-11s %-25s %6d %6d %6.2f\n", s->id, s->name, s->courseCount,
           sumCredits(s->courses, s->courseCount), calcGpa(s));
}

static void printHeader(void)
{
    printf("%-11s %-25s %6s %6s %6s\n", "ID", "Ner", "Hich.", "Kredit", "Golch");
    printf("----------------------------------------------------------\n");
}

void searchById(const Student *list, int count)
{
    char id[ID_LEN];
    int idx;

    readLine("Haih ID: ", id, sizeof id);
    idx = findById(list, count, id);
    if (idx < 0) {
        printf("'%s' ID-tai oyutan oldsongui.\n", id);
        return;
    }
    printHeader();
    printRow(&list[idx]);
}

/* Nernii heseg (jishee "Bat") orson buh oyutniig haruulna */
void searchByName(const Student *list, int count)
{
    char key[NAME_LEN];
    int i, found = 0;

    readLine("Haih ner (heseg ch bolno): ", key, sizeof key);
    for (i = 0; i < count; i++) {
        if (strstr(list[i].name, key) != NULL) {
            if (found == 0) printHeader();
            printRow(&list[i]);
            found++;
        }
    }
    if (found == 0)
        printf("'%s' nertei oyutan oldsongui.\n", key);
    else
        printf("Niit %d oyutan oldloo.\n", found);
}

/* ---------- Burtgel oorchloh (zaagchaar) ---------- */
void addStudent(Student *list, int *count)
{
    Student *s;
    int i;

    if (*count >= MAX_STUDENTS) {
        printf("Burtgel duursen baina (%d).\n", MAX_STUDENTS);
        return;
    }
    s = &list[*count];
    readLine("Oyutnii ID: ", s->id, sizeof s->id);
    if (findById(list, *count, s->id) >= 0) {
        printf("'%s' ID-tai oyutan ali hediin baina.\n", s->id);
        return;
    }
    readLine("Ner: ", s->name, sizeof s->name);
    s->courseCount = readInt("Hicheeliin too (0-10): ", 0, MAX_COURSES);
    for (i = 0; i < s->courseCount; i++) {
        printf("-- %d-r hicheel --\n", i + 1);
        readLine("  Hicheeliin ner: ", s->courses[i].name, sizeof s->courses[i].name);
        s->courses[i].credit = readInt("  Kredit (1-6): ", 1, 6);
        s->courses[i].score  = readFloat("  Onoo (0-100): ", 0, 100);
    }
    (*count)++;
    printf("Oyutan nemegdlee. Golch: %.2f\n", calcGpa(s));
}

void addCourse(Student *list, int count)
{
    char id[ID_LEN];
    int idx;
    Student *s;
    Course *c;

    readLine("Oyutnii ID: ", id, sizeof id);
    idx = findById(list, count, id);
    if (idx < 0) {
        printf("'%s' ID-tai oyutan oldsongui.\n", id);
        return;
    }
    s = &list[idx];
    if (s->courseCount >= MAX_COURSES) {
        printf("Hicheeliin too hyazgaart hursen (%d).\n", MAX_COURSES);
        return;
    }
    c = &s->courses[s->courseCount];
    readLine("Hicheeliin ner: ", c->name, sizeof c->name);
    c->credit = readInt("Kredit (1-6): ", 1, 6);
    c->score  = readFloat("Onoo (0-100): ", 0, 100);
    s->courseCount++;
    printf("Hicheel nemegdlee. Shine golch: %.2f\n", calcGpa(s));
}

void deleteStudent(Student *list, int *count)
{
    char id[ID_LEN];
    int idx, i;

    readLine("Ustgah oyutnii ID: ", id, sizeof id);
    idx = findById(list, *count, id);
    if (idx < 0) {
        printf("'%s' ID-tai oyutan oldsongui.\n", id);
        return;
    }
    if (readInt("Ustgah uu? (1-Tiim, 0-Ugui): ", 0, 1) == 0) {
        printf("Tsutsallaa.\n");
        return;
    }
    for (i = idx; i < *count - 1; i++)
        list[i] = list[i + 1];
    (*count)--;
    printf("Ustgagdlaa.\n");
}

/* ---------- Harah, eremblekh ---------- */
void listStudents(const Student *list, int count)
{
    int i;
    if (count == 0) {
        printf("Burtgeld oyutan alga.\n");
        return;
    }
    printHeader();
    for (i = 0; i < count; i++)
        printRow(&list[i]);
}

/* Golchoor buurahaar (bubble sort). Massivig zaagchaar oorchilno. */
void sortByGpa(Student *list, int count)
{
    int i, j;
    Student tmp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (calcGpa(&list[j]) < calcGpa(&list[j + 1])) {
                tmp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = tmp;
            }
        }
    }
    printf("Golchoor (ihees baga ruu) eremblegdlee:\n");
    listStudents(list, count);
}

void printTranscript(const Student *list, int count)
{
    char id[ID_LEN];
    int idx, i;
    const Student *s;

    readLine("Oyutnii ID: ", id, sizeof id);
    idx = findById(list, count, id);
    if (idx < 0) {
        printf("'%s' ID-tai oyutan oldsongui.\n", id);
        return;
    }
    s = &list[idx];
    printf("\n---------- DUNGIIN HUUDAS ----------\n");
    printf("ID: %s   Ner: %s\n\n", s->id, s->name);
    printf("%-25s %6s %6s %5s %5s\n", "Hicheel", "Kredit", "Onoo", "Dun", "Bal");
    for (i = 0; i < s->courseCount; i++) {
        const Course *c = &s->courses[i];
        printf("%-25s %6d %6.1f %5s %5.1f\n", c->name, c->credit, c->score,
               letterGrade(c->score), scoreToPoint(c->score));
    }
    printf("\nNiit kredit: %d   GOLCH: %.2f\n", sumCredits(s->courses, s->courseCount),
           calcGpa(s));
}

/* ---------- Fail ---------- */
/* Mor bur: ID|Ner|hicheeliinToo|hicheel|kredit|onoo|...| */
void loadData(const char *path, Student *list, int *count)
{
    FILE *fp = fopen(path, "r");
    int i, ok;

    *count = 0;
    if (fp == NULL) {
        printf("'%s' fail oldsongui, hooson burtgeleer ehelne.\n", path);
        return;
    }
    while (*count < MAX_STUDENTS) {
        Student *s = &list[*count];
        if (fscanf(fp, " %11[^|]|%39[^|]|%d|", s->id, s->name, &s->courseCount) != 3)
            break;                                    /* failiin togsgol */
        ok = (s->courseCount >= 0 && s->courseCount <= MAX_COURSES);
        for (i = 0; ok && i < s->courseCount; i++) {
            Course *c = &s->courses[i];
            if (fscanf(fp, "%29[^|]|%d|%f|", c->name, &c->credit, &c->score) != 3
                || c->score < 0 || c->score > 100 || c->credit < 1)
                ok = 0;
        }
        if (!ok) {
            printf("Anhaar: failiin %d-r mor buruu, tuunees hoish unshsangui.\n", *count + 1);
            break;
        }
        (*count)++;
    }
    fclose(fp);
}

/* Amjilttai bol 1, ugui bol 0 butsaana */
int saveData(const char *path, const Student *list, int count)
{
    FILE *fp = fopen(path, "w");
    int i, j;

    if (fp == NULL) {
        printf("Anhaar: '%s' failiig bichij chadsangui (data/ havtas baigaa esehiig shalgana uu).\n", path);
        return 0;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%d|", list[i].id, list[i].name, list[i].courseCount);
        for (j = 0; j < list[i].courseCount; j++)
            fprintf(fp, "%s|%d|%.1f|", list[i].courses[j].name,
                    list[i].courses[j].credit, list[i].courses[j].score);
        fprintf(fp, "\n");
    }
    fclose(fp);
    return 1;
}
