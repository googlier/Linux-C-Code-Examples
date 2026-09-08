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
    printf("Drawing a circle\n");
}

void drawSquare() {
    printf("Drawing a square\n");
}

Shape* getShape(char shapeType[]) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape *shape = (Shape*) malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape *shape = (Shape*) malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Shape* circle = getShape("CIRCLE");
    if (circle != NULL) {
        circle->draw();
    }

    Shape* square = getShape("SQUARE");
    if (square != NULL) {
        square->draw();
    }

    free(circle);
    free(square);

    return 0;
}