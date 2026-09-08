#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory pattern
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
    printf("Drawing a Circle\n");
}

void drawRectangle(void) {
    printf("Drawing a Rectangle\n");
}

Shape* createCircle(int radius) {
    Circle *circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createRectangle(int width, int height) {
    Rectangle *rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    rectangle->width = width;
    rectangle->height = height;
    return (Shape*)rectangle;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    Shape *shape;

    if (choice == 0) {
        shape = createCircle(rand() % 10);
    } else {
        shape = createRectangle(rand() % 10, rand() % 10);
    }

    shape->draw();

    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}