#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape shape;
    int width;
    int height;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createRectangle(int width, int height) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    rectangle->width = width;
    rectangle->height = height;
    return (Shape*)rectangle;
}

// Strategy Pattern
typedef struct DrawingStrategy {
    void (*draw)(Shape*);
} DrawingStrategy;

void drawShape(Shape* shape, DrawingStrategy* strategy) {
    strategy->draw(shape);
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Shape* shape;
    DrawingStrategy strategy = {drawShape};

    if (choice == 0) {
        shape = createCircle(rand() % 10);
    } else {
        shape = createRectangle(rand() % 10, rand() % 10);
    }

    drawShape(shape, &strategy);

    return 0;
}