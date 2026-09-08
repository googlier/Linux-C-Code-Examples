#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int size;
} PointSet;

void addPoint(PointSet *set, int x, int y) {
    set->points = realloc(set->points, (set->size + 1) * sizeof(Point));
    set->points[set->size].x = x;
    set->points[set->size].y = y;
    set->size++;
}

void printPointSet(PointSet *set) {
    for (int i = 0; i < set->size; i++) {
        printf("Point %d: (%d, %d)\n", i, set->points[i].x, set->points[i].y);
    }
}

void freePointSet(PointSet *set) {
    free(set->points);
}

int main() {
    srand(time(NULL));
    PointSet set = {NULL, 0};
    for (int i = 0; i < 10; i++) {
        addPoint(&set, rand() % 100, rand() % 100);
    }
    printPointSet(&set);
    freePointSet(&set);
    return 0;
}