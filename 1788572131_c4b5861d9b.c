#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int value) {
    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance_count++;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "RECTANGLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    getInstance(42);
    printf("Singleton Value: %d\n", instance->value);

    // Factory Pattern Usage
    char* shapeType = rand() % 2 == 0 ? "CIRCLE" : "RECTANGLE";
    Shape* shape = createShape(shapeType);
    shape->draw();

    return 0;
}