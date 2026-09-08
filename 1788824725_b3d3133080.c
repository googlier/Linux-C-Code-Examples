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
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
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
    srand(time(NULL));

    // Singleton Pattern
    Singleton *singletonInstance1 = getInstance();
    Singleton *singletonInstance2 = getInstance();
    printf("Singleton Data: %d\n", singletonInstance1->data);
    printf("Singleton Instances Same? %d\n", singletonInstance1 == singletonInstance2);

    // Factory Pattern
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape *shape = createShape(shapeType);
    shape->draw();

    free(shape);
    return 0;
}