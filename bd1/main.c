/*
 * APL121 - Bie daalt #1 - Code Quest
 * Sedev #20: Uvliin tulsh (Winter fuel)
 *
 * Ger horoolliin ailiin 7 honogiin saijruulsan tulshnii hereglee,
 * zardliig agaariin hemees hamaaruulan tootsoolno.
 *
 * Compile:  gcc main.c -o quest
 * Run:      ./quest        (Windows: quest.exe)
 */

#include <stdio.h>

#define DAYS 7

/* Ded algoritm 1: hamgiin ikh zardaltai odriin indexiig haina (hailt) */
int FindMaxDay(double costs[], int n)
{
    int idx = 0;
    int j;
    for (j = 1; j <= n - 1; j++) {
        if (costs[j] > costs[idx]) {
            idx = j;
        }
    }
    return idx;
}

/* Ded algoritm 2: 7 honogiin niit shuudaigaar hemnelttiin zovlomj hevlene */
void PrintAdvice(double totalBags)
{
    if (totalBags >= 12) {
        printf("Zovlomj: Tulsh mash ikh zartsuulj baina. Geriin bureesee nemj, haalga tsonhnii zavsriig bituulerei.\n");
    } else if (totalBags >= 7) {
        printf("Zovlomj: Dundaj hereglee. Tulshee boonoor avbal ulam hemnelttei.\n");
    } else {
        printf("Zovlomj: Hereglee baga baina. Odoogiin dadlaa hadgalaarai.\n");
    }
}

int main(void)
{
    const char *dayName[DAYS] = {"Davaa", "Myagmar", "Lkhagva", "Purev",
                                 "Baasan", "Byamba", "Nyam"};
    int temp[DAYS];
    const char *level[DAYS];
    double bags[DAYS];
    double cost[DAYS];

    int price;          /* neg shuudai tulshnii une (tugrug)   */
    int walls;          /* geriin haniin too: 4, 5, 6, 8       */
    double coef;        /* geriin hemjeenii koeffitsient        */
    double baseBags;    /* 5 hanatai gert ogdort hereglegdeh shuudai */
    double totalBags = 0;
    double totalCost = 0;
    double monthCost;
    int maxDay;
    int i;
    int c;

    printf("=== Uvliin tulsh: 7 honogiin zardal ===\n");

    /* Oroltiin shalgalt: une 1000-20000 hoorond baih yostoi */
    do {
        printf("Neg shuudai tulshnii une (1000-20000 tugrug): ");
        if (scanf("%d", &price) != 1) {
            price = 0;                       /* useg oruulbal buruu gej uzne */
        }
        while ((c = getchar()) != '\n' && c != EOF) { }
    } while (price < 1000 || price > 20000);

    /* Oroltiin shalgalt: zovhon 4, 5, 6, 8 hana */
    do {
        printf("Geriin haniin too (4, 5, 6, 8): ");
        if (scanf("%d", &walls) != 1) {
            walls = 0;
        }
        while ((c = getchar()) != '\n' && c != EOF) { }
    } while (walls != 4 && walls != 5 && walls != 6 && walls != 8);

    /* Geriin hemjeenii koeffitsient (else-if shat) */
    if (walls == 4) {
        coef = 0.8;
    } else if (walls == 5) {
        coef = 1.0;
    } else if (walls == 6) {
        coef = 1.2;
    } else {
        coef = 1.5;
    }

    for (i = 0; i <= DAYS - 1; i++) {
        /* Oroltiin shalgalt: hem -50..15 hoorond */
        do {
            printf("%s garigiin hem (-50..15 C): ", dayName[i]);
            if (scanf("%d", &temp[i]) != 1) {
                temp[i] = 999;
            }
            while ((c = getchar()) != '\n' && c != EOF) { }
        } while (temp[i] < -50 || temp[i] > 15);

        /* Hergleenii tuvshin hemees hamaarna (else-if shat) */
        if (temp[i] >= 0) {
            level[i] = "Baga";
            baseBags = 0.5;
        } else if (temp[i] >= -10) {
            level[i] = "Dund";
            baseBags = 1.0;
        } else if (temp[i] >= -20) {
            level[i] = "Ikh";
            baseBags = 1.5;
        } else if (temp[i] >= -30) {
            level[i] = "Mash ikh";
            baseBags = 2.0;
        } else {
            level[i] = "Ontsgoi";
            baseBags = 2.5;
        }

        bags[i] = baseBags * coef;
        cost[i] = bags[i] * price;
        totalBags = totalBags + bags[i];
        totalCost = totalCost + cost[i];
    }

    /* 7 honogiin husnegt */
    printf("\n%-10s %6s %-10s %8s %12s\n", "Odor", "Hem", "Tuvshin", "Shuudai", "Zardal");
    printf("---------------------------------------------------\n");
    for (i = 0; i <= DAYS - 1; i++) {
        printf("%-10s %6d %-10s %8.2f %12.2f\n",
               dayName[i], temp[i], level[i], bags[i], cost[i]);
    }
    printf("---------------------------------------------------\n");

    monthCost = totalCost / 7 * 30;
    printf("7 honogiin niit shuudai: %.2f\n", totalBags);
    printf("7 honogiin niit zardal: %.2f tugrug\n", totalCost);
    printf("Sariin (30 hon) barimjaa zardal: %.2f tugrug\n", monthCost);

    /* Hailt: hamgiin ikh zartsuulsan odor */
    maxDay = FindMaxDay(cost, DAYS);
    printf("Hamgiin ikh zartsuulsan odor: %s (%d C, %.2f tugrug)\n",
           dayName[maxDay], temp[maxDay], cost[maxDay]);

    PrintAdvice(totalBags);

    return 0;
}
