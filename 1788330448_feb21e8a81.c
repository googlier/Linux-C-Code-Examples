#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance[0] = instance;
    }
    return instance;
}

// Factory Method Design Pattern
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
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->base.draw = drawSquare;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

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
    }

    return 0;
}