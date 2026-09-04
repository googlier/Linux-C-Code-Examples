#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int count;
} Shape;

void addPoint(Shape *shape, int x, int y) {
    shape->points = realloc(shape->points, (shape->count + 1) * sizeof(Point));
    shape->points[shape->count].x = x;
    shape->points[shape->count].y = y;
    shape->count++;
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double perimeter(Shape shape) {
    double p = 0;
    for (int i = 0; i < shape.count; i++) {
        if (i == shape.count - 1) {
            p += distance(shape.points[i], shape.points[0]);
        } else {
            p += distance(shape.points[i], shape.points[i + 1]);
        }
    }
    return p;
}

int main() {
    srand(time(0));
    Shape shape;
    shape.points = NULL;
    shape.count = 0;

    for (int i = 0; i < rand() % 5 + 3; i++) {
        addPoint(&shape, rand() % 10, rand() % 10);
    }

    printf("Perimeter: %.2f\n", perimeter(shape));

    free(shape.points);

    return 0;
}