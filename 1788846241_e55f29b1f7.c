#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Design Pattern
typedef struct {
    int (*create)();
} ShapeFactory;

typedef struct {
    void (*draw)();
} Shape;

Shape* createCircle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = (void (*)())printf("Drawing a Circle\n");
    return circle;
}

Shape* createSquare() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = (void (*)())printf("Drawing a Square\n");
    return square;
}

ShapeFactory circleFactory = {createCircle};
ShapeFactory squareFactory = {createSquare};

Shape* (*shapeFactories[])(void) = {circleFactory.create, squareFactory.create};
int shapeCount = sizeof(shapeFactories) / sizeof(shapeFactories[0]);

int main() {
    srand(time(0));
    int randomIndex = rand() % shapeCount;
    Shape* shape = shapeFactories[randomIndex]();
    shape->draw();
    free(shape);
    return 0;
}