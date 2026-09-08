#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createCircle() {
    Circle *circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare() {
    Square *square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

int main() {
    srand(time(0));

    Shape* shapes[SIZE];
    for (int i = 0; i < SIZE; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createCircle();
        } else {
            shapes[i] = createSquare();
        }
    }

    for (int i = 0; i < SIZE; i++) {
        shapes[i]->draw();
    }

    for (int i = 0; i < SIZE; i++) {
        free(shapes[i]);
    }

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}