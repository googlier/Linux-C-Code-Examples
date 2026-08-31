#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef enum ShapeType {
    CIRCLE,
    SQUARE,
    RECTANGLE
} ShapeType;

typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

void drawRectangle() {
    printf("Drawing a Rectangle\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    switch(type) {
        case CIRCLE:
            shape->draw = drawCircle;
            break;
        case SQUARE:
            shape->draw = drawSquare;
            break;
        case RECTANGLE:
            shape->draw = drawRectangle;
            break;
        default:
            printf("Unknown Shape Type\n");
            break;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    ShapeType shapeType = (ShapeType)(rand() % 3);
    Shape* shape = createShape(shapeType);
    shape->draw();

    free(shape);

    return 0;
}