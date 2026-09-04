#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape;
    switch (type) {
        case TYPE_A:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawCircle;
            break;
        case TYPE_B:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawSquare;
            break;
        default:
            shape = NULL;
            break;
    }
    return shape;
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
    printf("Singleton Value: %d\n", instance->value);

    // Factory Method Usage
    ShapeType type = (ShapeType)(rand() % 2);
    Shape* shape = createShape(type);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}