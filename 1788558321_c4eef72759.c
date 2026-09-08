#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[MAX_LEN];
    int count;
} Shape;

typedef struct {
    Shape shape;
} Circle;

void initCircle(Circle *circle, int count, ...) {
    va_list args;
    va_start(args, count);
    for (int i = 0; i < count; i++) {
        circle->shape.points[i].x = va_arg(args, int);
        circle->shape.points[i].y = va_arg(args, int);
    }
    va_end(args);
    circle->shape.count = count;
}

void printCircle(Circle *circle) {
    printf("Circle with %d points:\n", circle->shape.count);
    for (int i = 0; i < circle->shape.count; i++) {
        printf("Point %d: (%d, %d)\n", i, circle->shape.points[i].x, circle->shape.points[i].y);
    }
}

int main() {
    Circle myCircle;
    initCircle(&myCircle, 3, 0, 0, 5, 0, 10, 0);
    printCircle(&myCircle);
    return 0;
}