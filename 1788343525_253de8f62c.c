#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape *shape = (Shape*)malloc(sizeof(Shape));
    if (type == 'C') {
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));

    // Using Singleton Pattern
    Singleton* singletonInstance = getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Using Factory Pattern
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();

    return 0;
}