#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)(void);
} Circle;

typedef struct Square {
    Shape shape;
    void (*draw)(void);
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

int main(void) {
    srand(time(NULL));
    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createCircle();
        } else {
            shapes[i] = createSquare();
        }
    }
    for (int i = 0; i < 5; i++) {
        shapes[i]->draw();
        free(shapes[i]);
    }
    return 0;
}