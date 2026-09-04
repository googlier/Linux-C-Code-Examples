#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int count;
} Shape;

void init_shape(Shape *shape, int count) {
    shape->points = malloc(count * sizeof(Point));
    shape->count = count;
}

void free_shape(Shape *shape) {
    free(shape->points);
}

void add_point(Shape *shape, int x, int y) {
    if (shape->count > 0) {
        shape->points[shape->count - 1] = (Point){x, y};
    }
}

void draw_shape(Shape *shape) {
    for (int i = 0; i < shape->count; i++) {
        printf("(%d, %d)\n", shape->points[i].x, shape->points[i].y);
    }
}

int main() {
    srand(time(NULL));

    Shape *shape = malloc(sizeof(Shape));
    init_shape(shape, 5);

    add_point(shape, rand() % 100, rand() % 100);
    add_point(shape, rand() % 100, rand() % 100);
    add_point(shape, rand() % 100, rand() % 100);
    add_point(shape, rand() % 100, rand() % 100);
    add_point(shape, rand() % 100, rand() % 100);

    draw_shape(shape);

    free_shape(shape);
    free(shape);

    return 0;
}