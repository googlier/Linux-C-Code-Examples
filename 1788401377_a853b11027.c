#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory pattern implementation
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape shape;
    int width;
    int height;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'c') {
        Circle *circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (shapeType == 'r') {
        Rectangle *rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->shape.draw = drawRectangle;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Using Singleton pattern
    Singleton *singleton = getSingletonInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Using Factory pattern
    char shapeType = rand() % 2 == 0 ? 'c' : 'r';
    Shape *shape = createShape(shapeType);
    if (shape) {
        shape->draw();
        free(shape);
    }

    return 0;
}