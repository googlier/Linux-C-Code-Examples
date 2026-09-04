#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Square {
    Shape base;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->base.draw = drawSquare;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape = choice ? createCircle() : createSquare();
    shape->draw();

    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    free(shape);

    return 0;
}