#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

void* Singleton(void* (*creator)()) {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        return creator();
    } else {
        return NULL;
    }
}

// Factory Design Pattern
typedef void (*ShapeFactory)();
typedef void (*ShapeDraw)();
typedef struct {
    ShapeDraw draw;
} Shape;

Shape* createCircle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = (ShapeDraw)printf;
    return circle;
}

Shape* createSquare() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = (ShapeDraw)printf;
    return square;
}

ShapeFactory shapeFactory[2] = {createCircle, createSquare};

// Strategy Design Pattern
typedef void (*Strategy)();
void strategyA() {
    printf("Strategy A\n");
}
void strategyB() {
    printf("Strategy B\n");
}
Strategy strategies[2] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    // Singleton Usage
    Shape* circle = (Shape*)Singleton(createCircle);
    if (circle) {
        circle->draw("Drawing Circle\n");
        free(circle);
    }

    // Factory Usage
    Shape* shape = shapeFactory[choice]();
    if (shape) {
        shape->draw("Drawing Shape\n");
        free(shape);
    }

    // Strategy Usage
    Strategy strategy = strategies[choice];
    strategy();

    return 0;
}