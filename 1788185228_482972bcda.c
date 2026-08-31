#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method
typedef struct {
    int (*create)();
} Shape;

typedef struct {
    Shape shape;
} Circle;

typedef struct {
    Shape shape;
} Square;

int createCircle() {
    printf("Circle created\n");
    return 0;
}

int createSquare() {
    printf("Square created\n");
    return 0;
}

Circle createCircleObject() {
    Circle circle;
    circle.shape.create = createCircle;
    return circle;
}

Square createSquareObject() {
    Square square;
    square.shape.create = createSquare;
    return square;
}

int main() {
    srand(time(NULL));

    if (rand() % 2 == 0) {
        Circle circle = createCircleObject();
        circle.shape.create();
    } else {
        Square square = createSquareObject();
        square.shape.create();
    }

    return 0;
}