#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method

typedef struct {
    void (*print)(void);
} Shape;

void CirclePrint(void) {
    printf("Circle\n");
}

void SquarePrint(void) {
    printf("Square\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->print = CirclePrint;
        return circle;
    } else if (shapeType == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->print = SquarePrint;
        return square;
    }
    return NULL;
}

int main(void) {
    srand(time(NULL));
    char shapeType = 'C' + rand() % 2; // Randomly choose between 'C' and 'S'

    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->print();
        free(shape);
    }

    return 0;
}