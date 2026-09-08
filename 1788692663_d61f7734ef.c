#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Shape* circle = (Shape*) malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 'R') {
        Shape* rectangle = (Shape*) malloc(sizeof(Shape));
        rectangle->draw = drawRectangle;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = (rand() % 2 == 0) ? 'C' : 'R';
    Shape* shape = createShape(shapeType);
    shape->draw();

    int value = rand() % 100;
    Singleton* singleton = getInstance(value);
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}