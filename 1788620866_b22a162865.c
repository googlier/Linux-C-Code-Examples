#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createCircle(void) {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = drawCircle;
    return circle;
}

Shape* createSquare(void) {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = drawSquare;
    return square;
}

// Abstract Factory Pattern
typedef struct ShapeFactory {
    Shape* (*createShape)(void);
} ShapeFactory;

Shape* createRandomShape(void) {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        return createCircle();
    } else {
        return createSquare();
    }
}

int main(void) {
    ShapeFactory* factory = (ShapeFactory*)malloc(sizeof(ShapeFactory));
    factory->createShape = createRandomShape;

    Shape* shape = factory->createShape();
    shape->draw();

    free(shape);
    free(factory);

    return 0;
}