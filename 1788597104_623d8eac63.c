#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
enum ShapeType { CIRCLE, SQUARE };

typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape base;
    float radius;
} Circle;

typedef struct Square {
    Shape base;
    float side;
} Square;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing Circle with radius %.2f\n", circle->radius);
}

void drawSquare(Shape* shape) {
    Square* square = (Square*)shape;
    printf("Drawing Square with side %.2f\n", square->side);
}

Shape* createCircle(float radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createSquare(float side) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->base.draw = drawSquare;
    square->side = side;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));

    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);

    Shape* shape;
    if (shapeType == CIRCLE) {
        shape = createCircle(rand() % 10 + 1);
    } else {
        shape = createSquare(rand() % 10 + 1);
    }

    shape->draw(shape);

    free(shape);

    return 0;
}