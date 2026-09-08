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
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(int shapeType) {
    if (shapeType == 1) {
        return (Shape*)malloc(sizeof(Circle));
    } else if (shapeType == 2) {
        return (Shape*)malloc(sizeof(Square));
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int shapeType = rand() % 2 + 1;
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}