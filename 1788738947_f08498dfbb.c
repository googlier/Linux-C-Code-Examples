#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

typedef struct ShapeFactory {
    Shape* (*createShape)(void);
} ShapeFactory;

Shape* createRandomShape(ShapeFactory* factory) {
    return factory->createShape();
}

int main() {
    srand(time(0));
    ShapeFactory circleFactory = {createCircle};
    ShapeFactory squareFactory = {createSquare};

    Shape* shape;
    if (rand() % 2 == 0) {
        shape = createRandomShape(&circleFactory);
    } else {
        shape = createRandomShape(&squareFactory);
    }

    shape->draw();
    free(shape);

    return 0;
}