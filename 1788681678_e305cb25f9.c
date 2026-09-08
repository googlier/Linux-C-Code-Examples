#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Pattern
typedef struct {
    void (*draw)(void);
} Shape;

typedef struct {
    Shape base;
    void drawCircle(void);
} Circle;

typedef struct {
    Shape base;
    void drawSquare(void);
} Square;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = (void (*)(void))drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->base.draw = (void (*)(void))drawSquare;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));
    Shape* shapes[10];
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createCircle();
        } else {
            shapes[i] = createSquare();
        }
        shapes[i]->draw();
    }
    for (int i = 0; i < 10; i++) {
        free(shapes[i]);
    }
    return 0;
}