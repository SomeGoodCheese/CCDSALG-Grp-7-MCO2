#ifndef SPIRE_H
#define SPIRE_H

#define FLOORS 12
#define COLS 8
#define CELLS (FLOORS * COLS)
#define MAX_STEP 2
#define MAP_COST 18

enum Goal { MOST_TREASURE, MOST_MYSTERY, SAFEST, MOST_DANGEROUS, CHEAPEST };

typedef struct {
    char aRoom[CELLS];           /* Zero means the position is empty. */
    int aMatrix[CELLS][CELLS];   /* 1 means there is a directed edge. */
    int aNext[CELLS][COLS];      /* List of destinations for each room. */
    int aDegree[CELLS];          /* Number of entries in each list. */
} Map;

typedef struct {
    int aRoom[FLOORS];           /* One room ID per floor. */
    int nScore;
} Route;

int generateMap(Map *pMap, int bBonus);
int edgeCost(const Map *pMap, int nFrom, int nTo);
int totalMapCost(const Map *pMap);
void printMap(const Map *pMap, int bBonus);
void findDFS(const Map *pMap, enum Goal eGoal, Route *pBest);
void findBFS(const Map *pMap, enum Goal eGoal, Route *pBest);

#endif
