#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

Point* createPoint(int x, int y) {
    Point* p = (Point*)malloc(sizeof(Point));
    p->x = x;
    p->y = y;
    return p;
}

void freePoint(Point* p) {
    free(p);
}

int distance(Point* p1, Point* p2) {
    return abs(p1->x - p2->x) + abs(p1->y - p2->y);
}

void bubbleSort(Point** points, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (distance(points[j], points[j + 1]) > distance(points[j + 1], points[j])) {
                Point* temp = points[j];
                points[j] = points[j + 1];
                points[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));

    int n = 10;
    Point** points = (Point**)malloc(n * sizeof(Point*));

    for (int i = 0; i < n; i++) {
        points[i] = createPoint(rand() % 100, rand() % 100);
    }

    bubbleSort(points, n);

    printf("Sorted points based on distance from origin:\n");
    for (int i = 0; i < n; i++) {
        printf("(%d, %d)\n", points[i]->x, points[i]->y);
        freePoint(points[i]);
    }

    free(points);

    return 0;
}