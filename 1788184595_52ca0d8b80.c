#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    int count;
} Polygon;

Polygon* createPolygon(int n) {
    Polygon *p = (Polygon*)malloc(sizeof(Polygon));
    p->points = (Point*)malloc(n * sizeof(Point));
    p->count = n;
    return p;
}

void freePolygon(Polygon *p) {
    free(p->points);
    free(p);
}

void fillPolygon(Polygon *p) {
    for (int i = 0; i < p->count; i++) {
        p->points[i].x = rand() % 100;
        p->points[i].y = rand() % 100;
    }
}

int isPointInPolygon(Polygon *p, Point q) {
    int j = p->count - 1;
    int inside = 0;
    for (int i = 0; i < p->count; i++) {
        if ((p->points[i].y > q.y) != (p->points[j].y > q.y) &&
            (q.x < (p->points[j].x - p->points[i].x) * (q.y - p->points[i].y) / (p->points[j].y - p->points[i].y) + p->points[i].x)) {
            inside = !inside;
        }
        j = i;
    }
    return inside;
}

int main() {
    srand(time(0));
    int n = 5;
    Polygon *poly = createPolygon(n);
    fillPolygon(poly);

    Point testPoint;
    testPoint.x = rand() % 100;
    testPoint.y = rand() % 100;

    if (isPointInPolygon(poly, testPoint)) {
        printf("Point is inside the polygon\n");
    } else {
        printf("Point is outside the polygon\n");
    }

    freePolygon(poly);
    return 0;
}