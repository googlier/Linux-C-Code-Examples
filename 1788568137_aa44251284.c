#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)();
} Circle;

typedef struct Square {
    Shape shape;
    void (*draw)();
} Square;

Shape* createShape(char type) {
    if (type == 'C') {
        Circle *circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = (void (*)())circle->draw;
        return (Shape*)circle;
    } else if (type == 'S') {
        Square *square = (Square*)malloc(sizeof(Square));
        square->shape.draw = (void (*)())square->draw;
        return (Shape*)square;
    }
    return NULL;
}

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

int main() {
    srand(time(NULL));
    Shape *shape = createShape('C');
    shape->draw();

    shape = createShape('S');
    shape->draw();

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}