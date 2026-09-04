#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand();
        instance->instance = instance;
    }
    return instance;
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

Shape* createCircle() {
    Shape *shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = (void (*)())printf("Drawing Circle\n");
    return shape;
}

Shape* createSquare() {
    Shape *shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = (void (*)())printf("Drawing Square\n");
    return shape;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape *shape = NULL;
    int choice = rand() % 2;
    if (choice == 0) {
        shape = createCircle();
    } else {
        shape = createSquare();
    }

    shape->draw();

    free(shape);

    return 0;
}