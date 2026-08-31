#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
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

int main() {
    srand(time(0));
    int choice = rand() % 2; // Randomly choose between 0 and 1

    Shape* shape;
    if (choice == 0) {
        shape = createCircle();
    } else {
        shape = createSquare();
    }

    shape->draw();

    free(shape);
    return 0;
}