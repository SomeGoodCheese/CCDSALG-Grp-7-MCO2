#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spire.h"

/* Pick exactly nNeeded columns, recording them from left to right. */
static void pickColumns(int aCol[], int nNeeded)
{
    int nCol, nPicked = 0;
    for (nCol = 0; nCol < COLS; nCol++) {
        if (rand() % (COLS - nCol) < nNeeded - nPicked) {
            aCol[nPicked++] = nCol;
        }
    }
}

/* Walk along two sorted rows. Moving forward in both lists prevents crossings.
   Moving just one index creates a branch or lets two paths meet. */
static int joinRows(Map *pMap, int nFloor, const int aLower[], int nLower,
                    const int aUpper[], int nUpper)
{
    int aLinks[COLS][COLS] = {{0}};
    int i = 0, j = 0, nMove, nFrom, nTo;

    while (i < nLower && j < nUpper) {
        if (abs(aLower[i] - aUpper[j]) > MAX_STEP)
            return 0;
        aLinks[i][j] = 1;

        if (i == nLower - 1)
            j++;                        /* Cover remaining upper rooms. */
        else if (j == nUpper - 1)
            i++;                        /* Cover remaining lower rooms. */
        else {
            nMove = rand() % 3;
            if (nMove == 0 || nMove == 2)
                i++;
            if (nMove == 1 || nMove == 2)
                j++;
        }
    }

    /* Commit the edges only after the whole row passes the distance check. */
    for (i = 0; i < nLower; i++) {
        nFrom = (nFloor - 1) * COLS + aLower[i];
        for (j = 0; j < nUpper; j++) {
            if (aLinks[i][j]) {
                nTo = nFloor * COLS + aUpper[j];
                pMap->aMatrix[nFrom][nTo] = 1;
                pMap->aNext[nFrom][pMap->aDegree[nFrom]++] = nTo;
            }
        }
    }
    return 1;
}

static char randomType(void)
{
    int nRoll = rand() % 100;
    if (nRoll < 40) return 'E';
    if (nRoll < 65) return '?';
    if (nRoll < 80) return 'T';
    if (nRoll < 95) return 'R';
    return 'M';
}

static int allowedType(const Map *pMap, int nId, char cType, int bBonus)
{
    int nFloor = nId / COLS;
    int nParent;

    /* Every room on the next-to-last floor leads to a final Rest. */
    if (cType == 'R' && nFloor == FLOORS - 2)
        return 0;
    if (cType == 'E' || (cType == '?' && !bBonus))
        return 1;

    for (nParent = (nFloor - 1) * COLS; nParent < nFloor * COLS; nParent++) {
        if (pMap->aMatrix[nParent][nId] && pMap->aRoom[nParent] == cType)
            return 0;
    }
    return 1;
}

static void fillRooms(Map *pMap, int nFloor, const int aCol[], int nCount,
                      int bBonus)
{
    int i, nId;
    char cType;
    for (i = 0; i < nCount; i++) {
        nId = nFloor * COLS + aCol[i];
        if (nFloor == 0)
            cType = 'E';
        else if (nFloor == FLOORS - 1)
            cType = 'R';
        else {
            do {
                cType = randomType();
            } while (!allowedType(pMap, nId, cType, bBonus));
        }
        pMap->aRoom[nId] = cType;
    }
}

/* Weights apply to the bonus map, which only contains listed transitions. */
int edgeCost(const Map *pMap, int nFrom, int nTo)
{
    char cFrom = pMap->aRoom[nFrom], cTo = pMap->aRoom[nTo];
    int nCost;

    if (cFrom == 'E' || cTo == 'E')
        nCost = 1;
    else if ((cFrom == 'T' && cTo == '?') || (cFrom == '?' && cTo == 'T'))
        nCost = 1;
    else if ((cFrom == 'R' && cTo == 'M') || (cFrom == 'M' && cTo == 'R'))
        nCost = 4;
    else if (cFrom == '?' && (cTo == 'R' || cTo == 'M'))
        nCost = 3;
    else if (cFrom == 'T' && (cTo == 'R' || cTo == 'M'))
        nCost = 2;
    else if ((cFrom == 'R' || cFrom == 'M') && (cTo == 'T' || cTo == '?'))
        nCost = 2;
    else
        return 0;  /* No weight is listed for this pair. */

    if (abs(nFrom % COLS - nTo % COLS) == 2)
        nCost++;
    return nCost;
}

int totalMapCost(const Map *pMap)
{
    int nFrom, i, nSum = 0;
    for (nFrom = 0; nFrom < CELLS; nFrom++)
        for (i = 0; i < pMap->aDegree[nFrom]; i++)
            nSum += edgeCost(pMap, nFrom, pMap->aNext[nFrom][i]);
    return nSum;
}

static int roomCount(int nFloor, int bBonus, int nForkFloor)
{
    if (nFloor == 0 || nFloor == FLOORS - 1) {
        if (bBonus) return 3;
        return 3 + rand() % 3;
    }
    /* A small bonus map leaves room in the budget for higher-cost edges. */
    if (bBonus) return 1 + (nFloor == nForkFloor);
    return 1 + rand() % COLS;
}

int generateMap(Map *pMap, int bBonus)
{
    int aLower[COLS], aUpper[COLS], nLower, nUpper;
    int nMapTry, nRowTry, nFloor, nForkFloor, bJoined;
    for (nMapTry = 0; nMapTry < 10000; nMapTry++) {
        memset(pMap, 0, sizeof(*pMap));
        nForkFloor = -1;
        if (bBonus && rand() % 2 == 0)
            nForkFloor = 2 + rand() % (FLOORS - 4);

        nLower = roomCount(0, bBonus, nForkFloor);
        pickColumns(aLower, nLower);
        fillRooms(pMap, 0, aLower, nLower, bBonus);
        for (nFloor = 1; nFloor < FLOORS; nFloor++) {
            bJoined = 0;
            for (nRowTry = 0; nRowTry < 80 && !bJoined; nRowTry++) {
                nUpper = roomCount(nFloor, bBonus, nForkFloor);
                pickColumns(aUpper, nUpper);
                bJoined = joinRows(pMap, nFloor, aLower, nLower, aUpper, nUpper);
            }
            if (!bJoined) break;
            fillRooms(pMap, nFloor, aUpper, nUpper, bBonus);
            memcpy(aLower, aUpper, nUpper * sizeof(int));
            nLower = nUpper;
        }
        if (nFloor == FLOORS && (!bBonus || totalMapCost(pMap) == MAP_COST))
            return 1;
    }
    return 0;
}

void printMap(const Map *pMap, int bBonus)
{
    int nFloor, nCol, nFrom, nTo, i;
    puts("\nROOM TABLE (room ID and type)");
    puts("E = Enemy, ? = Mystery, T = Treasure, R = Rest, M = Merchant");
    printf("Floor");
    for (nCol = 0; nCol < COLS; nCol++) printf("    C%d", nCol + 1);
    putchar('\n');
    for (nFloor = FLOORS - 1; nFloor >= 0; nFloor--) {
        printf("%5d", nFloor + 1);
        for (nCol = 0; nCol < COLS; nCol++) {
            nFrom = nFloor * COLS + nCol;
            if (pMap->aRoom[nFrom])
                printf("  %02d-%c", nFrom + 1, pMap->aRoom[nFrom]);
            else
                printf("     .");
        }
        putchar('\n');
    }

    puts("\nADJACENCY MATRIX (occupied IDs, row = from, column = to)");
    printf("ID ");
    for (nTo = 0; nTo < CELLS; nTo++)
        if (pMap->aRoom[nTo]) printf(" %2d", nTo + 1);
    putchar('\n');
    for (nFrom = 0; nFrom < CELLS; nFrom++) {
        if (pMap->aRoom[nFrom]) {
            printf("%2d ", nFrom + 1);
            for (nTo = 0; nTo < CELLS; nTo++)
                if (pMap->aRoom[nTo]) printf(" %2d", pMap->aMatrix[nFrom][nTo]);
            putchar('\n');
        }
    }

    puts("\nADJACENCY LIST (outgoing destinations)");
    if (bBonus) puts("Each destination shows its edge weight in parentheses.");
    for (nFrom = 0; nFrom < CELLS; nFrom++) {
        if (pMap->aRoom[nFrom]) {
            printf("%02d ->", nFrom + 1);
            if (pMap->aDegree[nFrom] == 0) printf(" end");
            for (i = 0; i < pMap->aDegree[nFrom]; i++) {
                nTo = pMap->aNext[nFrom][i];
                printf(" %02d", nTo + 1);
                if (bBonus) printf("(%d)", edgeCost(pMap, nFrom, nTo));
            }
            putchar('\n');
        }
    }
}
