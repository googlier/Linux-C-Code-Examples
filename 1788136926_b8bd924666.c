```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createCircle() {
    Circle *circle = (Circle *)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape *)circle;
}

Shape* createRectangle() {
    Rectangle *rectangle = (Rectangle *)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    return (Shape *)rectangle;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        shape = createCircle();
    } else {
        shape = createRectangle();
    }

    shape->draw();

    Singleton *singleton = getInstance();
    singleton->data = 42;
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}
```