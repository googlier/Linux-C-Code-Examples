#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Square {
    Shape base;
} Square;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createCircle(void) {
    Circle *circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square *square = (Square*)malloc(sizeof(Square));
    square->base.draw = drawSquare;
    return (Shape*)square;
}

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        shape = createCircle();
    } else {
        shape = createSquare();
    }

    shape->draw();

    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}