#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern Implementation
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
    int randomNumber = rand() % 2;

    Shape* shape = NULL;

    if (randomNumber == 0) {
        shape = createCircle();
    } else {
        shape = createRectangle();
    }

    shape->draw();

    Singleton* singletonInstance = getInstance(randomNumber);
    printf("Singleton Data: %d\n", singletonInstance->data);

    return 0;
}