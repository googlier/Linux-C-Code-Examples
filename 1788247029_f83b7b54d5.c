#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape base;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape base;
    int width;
    int height;
} Rectangle;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing Circle with radius %d\n", circle->radius);
}

void drawRectangle(Shape* shape) {
    Rectangle* rectangle = (Rectangle*)shape;
    printf("Drawing Rectangle with width %d and height %d\n", rectangle->width, rectangle->height);
}

Shape* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createRectangle(int width, int height) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->base.draw = drawRectangle;
    rectangle->width = width;
    rectangle->height = height;
    return (Shape*)rectangle;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        int radius = rand() % 10;
        shape = createCircle(radius);
    } else {
        int width = rand() % 10;
        int height = rand() % 10;
        shape = createRectangle(width, height);
    }

    shape->draw(shape);

    free(shape);
    return 0;
}