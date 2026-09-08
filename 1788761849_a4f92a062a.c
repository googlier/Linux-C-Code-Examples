#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*draw)(int);
} Shape;

typedef struct {
    Shape shape;
    int radius;
} Circle;

typedef struct {
    Shape shape;
    int width;
    int height;
} Rectangle;

void drawCircle(int radius) {
    printf("Drawing Circle with radius %d\n", radius);
}

void drawRectangle(int width, int height) {
    printf("Drawing Rectangle with width %d and height %d\n", width, height);
}

Circle* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return circle;
}

Rectangle* createRectangle(int width, int height) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    rectangle->width = width;
    rectangle->height = height;
    return rectangle;
}

int main() {
    srand(time(NULL));

    int shapeType = rand() % 2;
    Shape* shape;

    if (shapeType == 0) {
        shape = (Shape*)createCircle(rand() % 10 + 1);
    } else {
        shape = (Shape*)createRectangle(rand() % 10 + 1, rand() % 10 + 1);
    }

    shape->draw(shapeType == 0 ? ((Circle*)shape)->radius : ((Rectangle*)shape)->width);

    free(shape);

    return 0;
}