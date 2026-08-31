#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef enum {TYPE_A, TYPE_B} ShapeType;

typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawA(void) {
    printf("Drawing Type A\n");
}

void drawB(void) {
    printf("Drawing Type B\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    switch (type) {
        case TYPE_A:
            shape->draw = drawA;
            break;
        case TYPE_B:
            shape->draw = drawB;
            break;
        default:
            printf("Unknown shape type\n");
            free(shape);
            return NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    // Factory Pattern Usage
    ShapeType shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}