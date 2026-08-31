#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
    int radius;
} Circle;

typedef struct Square {
    Shape base;
    int side;
} Square;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createSquare(int side) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->base.draw = drawSquare;
    square->side = side;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Shape* shape;

    if (choice == 0) {
        shape = createCircle(rand() % 10 + 1);
    } else {
        shape = createSquare(rand() % 10 + 1);
    }

    shape->draw();
    free(shape);
    return 0;
}