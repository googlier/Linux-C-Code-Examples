#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawRectangle(void) {
    printf("Drawing a Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "Rectangle") == 0) {
        Shape* rectangle = (Shape*)malloc(sizeof(Shape));
        rectangle->draw = drawRectangle;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    char* shapeType = (rand() % 2 == 0) ? "Circle" : "Rectangle";
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    if (shape != NULL) {
        free(shape);
    }

    return 0;
}