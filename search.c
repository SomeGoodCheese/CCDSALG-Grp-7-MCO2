#include "spire.h"

/* The first room counts as a visit, but it has no incoming edge cost. */
static int points(const Map *pMap, enum Goal eGoal, int nFrom, int nTo)
{
    if (eGoal == CHEAPEST) {
        if (nFrom < 0) return 0;
        return edgeCost(pMap, nFrom, nTo);
    }
    if (eGoal == MOST_TREASURE) return pMap->aRoom[nTo] == 'T';
    if (eGoal == MOST_MYSTERY) return pMap->aRoom[nTo] == '?';
    return pMap->aRoom[nTo] == 'E';
}

static int isBetter(enum Goal eGoal, int nNew, int nOld)
{
    if (nOld == -1) return 1;   /* No route has been recorded yet. */
    if (eGoal == SAFEST || eGoal == CHEAPEST) return nNew < nOld;
    return nNew > nOld;
}

static void visitDFS(const Map *pMap, enum Goal eGoal, int nRoom, int nScore,
                     Route *pTrail, Route *pBest)
{
    int nFloor = nRoom / COLS;
    int i, nNext;
    pTrail->aRoom[nFloor] = nRoom;
    if (nFloor == FLOORS - 1) {
        if (isBetter(eGoal, nScore, pBest->nScore)) {
            pTrail->nScore = nScore;
            *pBest = *pTrail;
        }
        return;
    }
    for (i = 0; i < pMap->aDegree[nRoom]; i++) {
        nNext = pMap->aNext[nRoom][i];
        visitDFS(pMap, eGoal, nNext, nScore + points(pMap, eGoal, nRoom, nNext),
                 pTrail, pBest);
    }
}

void findDFS(const Map *pMap, enum Goal eGoal, Route *pBest)
{
    int nStart;
    Route sTrail;
    pBest->nScore = -1;
    for (nStart = 0; nStart < COLS; nStart++) {
        if (pMap->aRoom[nStart])
            visitDFS(pMap, eGoal, nStart, points(pMap, eGoal, -1, nStart),
                     &sTrail, pBest);
    }
}

void findBFS(const Map *pMap, enum Goal eGoal, Route *pBest)
{
    int aQueue[CELLS], aScore[CELLS], aParent[CELLS];
    int nFront = 0, nBack = 0, nBestEnd = -1;
    int nRoom, nNext, nNew, i, nFloor;

    for (nRoom = 0; nRoom < CELLS; nRoom++) {
        aScore[nRoom] = -1;
        aParent[nRoom] = -1;
    }
    for (nRoom = 0; nRoom < COLS; nRoom++) {
        if (pMap->aRoom[nRoom]) {
            aScore[nRoom] = points(pMap, eGoal, -1, nRoom);
            aQueue[nBack++] = nRoom;
        }
    }

    pBest->nScore = -1;
    while (nFront < nBack) {
        nRoom = aQueue[nFront++];
        if (nRoom / COLS == FLOORS - 1 &&
            isBetter(eGoal, aScore[nRoom], pBest->nScore)) {
            pBest->nScore = aScore[nRoom];
            nBestEnd = nRoom;
        }
        for (i = 0; i < pMap->aDegree[nRoom]; i++) {
            nNext = pMap->aNext[nRoom][i];
            nNew = aScore[nRoom] + points(pMap, eGoal, nRoom, nNext);
            if (aScore[nNext] == -1)
                aQueue[nBack++] = nNext;
            /* All parents are on the previous floor. A later parent can
               improve the score before this room leaves the FIFO queue. */
            if (isBetter(eGoal, nNew, aScore[nNext])) {
                aScore[nNext] = nNew;
                aParent[nNext] = nRoom;
            }
        }
    }

    if (nBestEnd >= 0) {
        nRoom = nBestEnd;
        for (nFloor = FLOORS - 1; nFloor >= 0; nFloor--) {
            pBest->aRoom[nFloor] = nRoom;
            nRoom = aParent[nRoom];
        }
    }
}
