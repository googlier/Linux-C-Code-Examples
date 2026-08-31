#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'c') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'r') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = rand() % 2 == 0 ? 'c' : 'r';

    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->draw();
        free(shape);
    }

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}