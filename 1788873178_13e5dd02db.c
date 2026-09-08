#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point* points;
    int size;
} Polygon;

Polygon* create_polygon(int size) {
    Polygon* poly = (Polygon*)malloc(sizeof(Polygon));
    poly->points = (Point*)malloc(size * sizeof(Point));
    poly->size = size;
    return poly;
}

void add_point(Polygon* poly, int x, int y) {
    poly->points[poly->size].x = x;
    poly->points[poly->size].y = y;
    poly->size++;
}

void free_polygon(Polygon* poly) {
    free(poly->points);
    free(poly);
}

int main() {
    srand(time(NULL));
    int size = rand() % 5 + 3;
    Polygon* poly = create_polygon(size);

    for (int i = 0; i < poly->size; i++) {
        poly->points[i].x = rand() % 100;
        poly->points[i].y = rand() % 100;
    }

    for (int i = 0; i < poly->size; i++) {
        printf("Point %d: (%d, %d)\n", i, poly->points[i].x, poly->points[i].y);
    }

    free_polygon(poly);
    return 0;
}