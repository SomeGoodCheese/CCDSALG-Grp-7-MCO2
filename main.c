#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "spire.h"

static const char *aGoalName[] = {
    "Most treasure", "Most mystery", "Safest", "Most dangerous", "Lowest cost"
};

static void printRoute(const Map *pMap, const Route *pRoute)
{
    int nFloor, nId;
    for (nFloor = 0; nFloor < FLOORS; nFloor++) {
        nId = pRoute->aRoom[nFloor];
        if (nFloor > 0) printf(" -> ");
        printf("%02d-%c", nId + 1, pMap->aRoom[nId]);
    }
    putchar('\n');
}

/* Time just the search. Repeating it makes short runs easier to measure. */
static double timeSearch(const Map *pMap, enum Goal eGoal, int bUseBFS,
                         Route *pBest)
{
    int i, nRuns = 0;
    clock_t nStart = clock(), nEnd;
    double dSeconds;
    do {
        for (i = 0; i < 100; i++) {
            if (bUseBFS) findBFS(pMap, eGoal, pBest);
            else findDFS(pMap, eGoal, pBest);
        }
        nRuns += 100;
        nEnd = clock();
        if (nStart == (clock_t)-1 || nEnd == (clock_t)-1) return -1;
        dSeconds = ((double)nEnd - (double)nStart) / CLOCKS_PER_SEC;
    } while (dSeconds < 0.04);
    return dSeconds * 1000000.0 / nRuns;
}

int main(int argc, char *argv[])
{
    Map sMap;
    Route sBest;
    unsigned int nSeed = (unsigned int)time(NULL);
    unsigned long nInput;
    char *pEnd;
    enum Goal eGoal, eLast = MOST_DANGEROUS;
    int bBonus = 0, bUseBFS;
    double dTime;

    if (argc > 3 || (argc == 3 && strcmp(argv[2], "bonus") != 0)) {
        fprintf(stderr, "Usage: %s [seed [bonus]]\n", argv[0]);
        return 1;
    }
    if (argc >= 2) {
        errno = 0;
        nInput = strtoul(argv[1], &pEnd, 10);
        if (argv[1][0] < '0' || argv[1][0] > '9' || *pEnd != '\0' ||
            errno == ERANGE || nInput > UINT_MAX) {
            fprintf(stderr, "Enter a whole-number seed from 0 to %u.\n", UINT_MAX);
            return 1;
        }
        nSeed = (unsigned int)nInput;
    }
    if (argc == 3) {
        bBonus = 1;
        eLast = CHEAPEST;
    }

    srand(nSeed);
    if (!generateMap(&sMap, bBonus)) {
        fprintf(stderr, "Could not generate a valid map. Try a different seed.\n");
        return 1;
    }
    printf("SPIRE MAP | %s | seed %u\n", bBonus ? "bonus" : "standard", nSeed);
    printMap(&sMap, bBonus);
    if (bBonus)
        printf("\nTotal map cost (sum of all edge weights) = %d\n",
               totalMapCost(&sMap));

    puts("\nROUTES (timing is the average per search)");
    for (eGoal = MOST_TREASURE; eGoal <= eLast; eGoal++) {
        printf("\n%s\n", aGoalName[eGoal]);
        for (bUseBFS = 0; bUseBFS <= 1; bUseBFS++) {
            dTime = timeSearch(&sMap, eGoal, bUseBFS, &sBest);
            printf("%s | score %d | ", bUseBFS ? "BFS" : "DFS", sBest.nScore);
            if (dTime < 0) printf("timer unavailable\n");
            else printf("%.3f us/search\n", dTime);
            printRoute(&sMap, &sBest);
        }
    }
    return 0;
}
