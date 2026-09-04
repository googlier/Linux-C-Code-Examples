#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

Point createPoint(int x, int y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

void printPoint(Point p) {
    printf("Point: (%d, %d)\n", p.x, p.y);
}

typedef struct {
    Point *points;
    int size;
} Shape;

Shape createShape(int size) {
    Shape shape;
    shape.points = (Point *)malloc(size * sizeof(Point));
    shape.size = size;
    return shape;
}

void addPoint(Shape *shape, Point p) {
    if (shape->size > 0) {
        shape->points[shape->size - 1] = p;
    }
}

void printShape(Shape shape) {
    printf("Shape with %d points:\n", shape.size);
    for (int i = 0; i < shape.size; i++) {
        printPoint(shape.points[i]);
    }
}

void freeShape(Shape shape) {
    free(shape.points);
}

int main() {
    srand(time(NULL));
    Shape shape = createShape(3);
    addPoint(&shape, createPoint(rand() % 100, rand() % 100));
    addPoint(&shape, createPoint(rand() % 100, rand() % 100));
    addPoint(&shape, createPoint(rand() % 100, rand() % 100));
    printShape(shape);
    freeShape(shape);
    return 0;
}