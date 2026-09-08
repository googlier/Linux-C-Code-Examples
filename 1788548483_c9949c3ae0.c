#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    Shape* shape;
    if (type == 1) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (type == 2) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    shape->draw();

    free(shape);
    free(singleton);

    return 0;
}