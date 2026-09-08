#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        srand(time(NULL));
    }
    return rand() % 100;
}

// Factory Method Design Pattern
typedef struct {
    int (*generate)(void);
} Shape;

typedef struct {
    Shape shape;
} Circle;

typedef struct {
    Shape shape;
} Square;

Circle createCircle() {
    Circle circle = { .shape = { .generate = getInstance } };
    return circle;
}

Square createSquare() {
    Square square = { .shape = { .generate = getInstance } };
    return square;
}

int main() {
    Circle circle = createCircle();
    Square square = createSquare();

    printf("Circle Value: %d\n", circle.shape.generate());
    printf("Square Value: %d\n", square.shape.generate());

    return 0;
}