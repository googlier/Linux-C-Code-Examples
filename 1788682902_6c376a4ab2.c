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

// Strategy Pattern
typedef void (*DrawingStrategy)(void);

typedef struct Drawer {
    DrawingStrategy strategy;
} Drawer;

void drawShape(Shape* shape) {
    shape->draw();
}

int main(void) {
    srand(time(NULL));
    Drawer* drawer = (Drawer*)malloc(sizeof(Drawer));

    if (rand() % 2 == 0) {
        drawer->strategy = (DrawingStrategy)createCircle;
    } else {
        drawer->strategy = (DrawingStrategy)createSquare;
    }

    Shape* shape = drawer->strategy();
    drawShape(shape);

    free(shape);
    free(drawer);

    return 0;
}