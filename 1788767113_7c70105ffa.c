#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern

typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

Shape* createCircle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = drawCircle;
    return circle;
}

Shape* createSquare() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = drawSquare;
    return square;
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
    }
    for (int i = 0; i < 10; i++) {
        shapes[i]->draw(shapes[i]);
    }
    for (int i = 0; i < 10; i++) {
        free(shapes[i]);
    }
    return 0;
}