#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing a circle\n");
}

void drawSquare() {
    printf("Drawing a square\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape;
    switch (type) {
        case TYPE_A:
            shape = malloc(sizeof(Shape));
            shape->draw = drawCircle;
            break;
        case TYPE_B:
            shape = malloc(sizeof(Shape));
            shape->draw = drawSquare;
            break;
        default:
            return NULL;
    }
    return shape;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    ShapeType shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    free(shape);
    return 0;
}