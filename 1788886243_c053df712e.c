#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory design pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)(void);
} Circle;

typedef struct Rectangle {
    Shape shape;
    void (*draw)(void);
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createRectangle(void) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    return (Shape*)rectangle;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        shape = createCircle();
    } else {
        shape = createRectangle();
    }

    shape->draw();

    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}