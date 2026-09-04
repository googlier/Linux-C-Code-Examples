#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

typedef struct {
    Shape shape;
} Circle;

typedef struct {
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

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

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