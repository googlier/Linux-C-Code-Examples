#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static void* instances[MAX_INSTANCES] = { NULL };
static int instance_count = 0;

void* Singleton_GetInstance(void* (*create_instance)()) {
    if (instance_count < MAX_INSTANCES && instances[instance_count] == NULL) {
        instances[instance_count++] = create_instance();
    }
    return instances[0];
}

// Factory Method Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

Shape* Circle_Create(void) {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = (void (*)(void))printf("Drawing a Circle\n");
    return circle;
}

Shape* Square_Create(void) {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = (void (*)(void))printf("Drawing a Square\n");
    return square;
}

// Abstract Factory Design Pattern
typedef struct {
    Shape* (*create_circle)(void);
    Shape* (*create_square)(void);
} ShapeFactory;

ShapeFactory* ShapeFactory_Create(void) {
    ShapeFactory* factory = (ShapeFactory*)malloc(sizeof(ShapeFactory));
    factory->create_circle = Circle_Create;
    factory->create_square = Square_Create;
    return factory;
}

int main() {
    ShapeFactory* factory = (ShapeFactory*)Singleton_GetInstance(ShapeFactory_Create);

    Shape* circle = factory->create_circle();
    circle->draw();

    Shape* square = factory->create_square();
    square->draw();

    free(circle);
    free(square);
    free(factory);

    return 0;
}