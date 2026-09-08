#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Rectangle {
    Shape base;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createRectangle(void) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->base.draw = drawRectangle;
    return (Shape*)rectangle;
}

// Singleton Pattern
Shape* shapeFactory = NULL;

Shape* getShapeFactory(void) {
    if (shapeFactory == NULL) {
        shapeFactory = createCircle();
    }
    return shapeFactory;
}

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* factory = getShapeFactory();

    if (choice == 0) {
        factory = createCircle();
    } else {
        factory = createRectangle();
    }

    factory->draw();

    return 0;
}