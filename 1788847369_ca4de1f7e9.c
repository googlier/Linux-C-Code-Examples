#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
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
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'S') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char shapeType = rand() % 2 ? 'C' : 'S';

    Shape* shape = createShape(shapeType);
    shape->draw();

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    free(shape);
    free(singleton->instance);

    return 0;
}