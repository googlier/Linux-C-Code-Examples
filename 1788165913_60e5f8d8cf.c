#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Square {
    Shape shape;
    int side;
} Square;

void drawCircle(Shape *shape) {
    Circle *circle = (Circle*)shape;
    printf("Drawing Circle with radius %d\n", circle->radius);
}

void drawSquare(Shape *shape) {
    Square *square = (Square*)shape;
    printf("Drawing Square with side %d\n", square->side);
}

Shape* createCircle(int radius) {
    Circle *circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createSquare(int side) {
    Square *square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    square->side = side;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Shape *shape;

    if (choice == 0) {
        shape = createCircle(rand() % 10 + 1);
    } else {
        shape = createSquare(rand() % 10 + 1);
    }

    shape->draw(shape);
    free(shape);

    return 0;
}