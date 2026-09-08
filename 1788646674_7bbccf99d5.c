#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    void (*draw)();
} Circle;

typedef struct Square {
    void (*draw)();
} Square;

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = (void (*)())printf("Drawing Circle\n");
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = (void (*)())printf("Drawing Square\n");
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Factory Pattern
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}