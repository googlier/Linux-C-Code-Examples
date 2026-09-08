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
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* getShape(char type) {
    if (type == 'C') {
        return (Shape*) malloc(sizeof(Shape));
    } else if (type == 'S') {
        return (Shape*) malloc(sizeof(Shape));
    }
    return NULL;
}

void (*shapeDraw[256])(void) = {drawCircle, drawSquare};

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape *shape = getShape(rand() % 2 + 67);
    shape->draw = shapeDraw[shape - (Shape*)67];
    shape->draw();

    free(singleton);
    free(shape);

    return 0;
}