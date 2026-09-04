#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

Shape* createCircle(void) {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = (void*)printf;
    return circle;
}

Shape* createSquare(void) {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = (void*)puts;
    return square;
}

typedef struct {
    Shape* (*factoryMethod)(void);
} Creator;

void draw(Shape* shape) {
    shape->draw();
}

int main() {
    srand(time(0));
    Creator* creator;
    if (rand() % 2 == 0) {
        creator = (Creator*)createCircle();
    } else {
        creator = (Creator*)createSquare();
    }
    draw(creator->factoryMethod());
    free(creator);
    return 0;
}