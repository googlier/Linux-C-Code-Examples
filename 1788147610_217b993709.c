#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape* shape;
    if (type == 'c') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (type == 's') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    char shapeType = 'c' + (rand() % 2); // Randomly choose between 'c' and 's'

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    Shape* shape = createShape(shapeType);
    shape->draw();

    free(shape);

    return 0;
}