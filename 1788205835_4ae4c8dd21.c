#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point* points;
    int count;
} Shape;

Shape* createShape(int count) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->points = (Point*)malloc(count * sizeof(Point));
    shape->count = count;
    for (int i = 0; i < count; i++) {
        shape->points[i].x = rand() % 100;
        shape->points[i].y = rand() % 100;
    }
    return shape;
}

void destroyShape(Shape* shape) {
    free(shape->points);
    free(shape);
}

int calculateArea(Shape* shape) {
    int area = 0;
    for (int i = 0; i < shape->count - 1; i++) {
        area += abs((shape->points[i].x * shape->points[i + 1].y) - (shape->points[i + 1].x * shape->points[i].y));
    }
    area += abs((shape->points[shape->count - 1].x * shape->points[0].y) - (shape->points[0].x * shape->points[shape->count - 1].y));
    return area / 2;
}

int main() {
    srand(time(NULL));
    int count = rand() % 5 + 3;
    Shape* shape = createShape(count);
    int area = calculateArea(shape);
    printf("Area of the shape: %d\n", area);
    destroyShape(shape);
    return 0;
}