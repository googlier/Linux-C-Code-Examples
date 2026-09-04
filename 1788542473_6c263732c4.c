#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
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
typedef enum {
    SIMPLE,
    COMPLEX
} ShapeType;

typedef struct {
    int type;
} Shape;

Shape* createShape(ShapeType type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->type = type;
    return shape;
}

// Strategy Design Pattern
typedef struct {
    void (*draw)(Shape*);
} DrawingStrategy;

void drawSimple(Shape* shape) {
    printf("Drawing simple shape\n");
}

void drawComplex(Shape* shape) {
    printf("Drawing complex shape\n");
}

DrawingStrategy strategies[] = {
    {drawSimple},
    {drawComplex}
};

void drawShape(Shape* shape) {
    strategies[shape->type].draw(shape);
}

int main() {
    srand(time(NULL));

    // Singleton Example
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Factory Example
    ShapeType type = rand() % 2;
    Shape* shape = createShape(type);

    // Strategy Example
    drawShape(shape);

    free(shape);
    free(singleton);

    return 0;
}