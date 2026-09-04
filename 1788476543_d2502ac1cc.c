#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory design pattern
typedef enum ShapeType {
    CIRCLE,
    SQUARE
} ShapeType;

typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape;
    switch (type) {
        case CIRCLE:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawCircle;
            break;
        case SQUARE:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawSquare;
            break;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    ShapeType type = rand() % 2;
    Shape* shape = createShape(type);
    shape->draw();

    free(shape);
    return 0;
}