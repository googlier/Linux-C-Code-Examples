#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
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

// Factory Pattern Implementation
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Rectangle {
    void (*draw)(void);
} Rectangle;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawRectangle() {
    printf("Drawing a Rectangle\n");
}

Shape* createShape(char *shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape *circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "RECTANGLE") == 0) {
        Shape *rectangle = (Shape*)malloc(sizeof(Rectangle));
        rectangle->draw = drawRectangle;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    char *shapeType = "CIRCLE"; // Randomly choose CIRCLE or RECTANGLE
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}