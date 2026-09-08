#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int type;
} Shape;

typedef Shape* ShapeFactory();

Shape* createCircle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->type = 1;
    return circle;
}

Shape* createSquare() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->type = 2;
    return square;
}

ShapeFactory* shapeFactory[] = {createCircle, createSquare};

// Strategy Design Pattern
typedef void (*ShapeDraw)(Shape*);

void drawCircle(Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(Shape* shape) {
    printf("Drawing Square\n");
}

ShapeDraw shapeDraw[] = {drawCircle, drawSquare};

int main() {
    srand(time(NULL));
    int randomType = rand() % 2;

    Shape* shape = shapeFactory[randomType]();
    shapeDraw[randomType](shape);

    free(shape);

    Singleton* singleton = getInstance();
    singleton->data = 42;

    return 0;
}