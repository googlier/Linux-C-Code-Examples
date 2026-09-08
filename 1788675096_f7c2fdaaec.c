#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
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
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

typedef struct ShapeFactory {
    Shape* (*createShape)(int);
} ShapeFactory;

Shape* createCircle(int type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = drawCircle;
    return shape;
}

Shape* createSquare(int type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = drawSquare;
    return shape;
}

ShapeFactory* createFactory(int type) {
    static ShapeFactory* factory = NULL;
    if (factory == NULL) {
        factory = (ShapeFactory*)malloc(sizeof(ShapeFactory));
        factory->createShape = (type == 1) ? createCircle : createSquare;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    ShapeFactory* factory = createFactory(rand() % 2);
    Shape* shape = factory->createShape(1);
    shape->draw();

    return 0;
}