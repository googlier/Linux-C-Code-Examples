#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* SingletonGetInstance(int newValue) {
    static Singleton* instance = NULL;
    static int createdInstances = 0;

    if (createdInstances < MAX_INSTANCES && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = newValue;
        createdInstances++;
    } else if (createdInstances >= MAX_INSTANCES) {
        printf("Max instances reached\n");
        return NULL;
    }

    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Rectangle {
    Shape base;
} Rectangle;

void CircleDraw(Shape* shape) {
    printf("Drawing Circle\n");
}

void RectangleDraw(Shape* shape) {
    printf("Drawing Rectangle\n");
}

Shape* CreateCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = (void (*)(Shape*))CircleDraw;
    return (Shape*)circle;
}

Shape* CreateRectangle() {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->base.draw = (void (*)(Shape*))RectangleDraw;
    return (Shape*)rectangle;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = SingletonGetInstance(randomValue);
    if (singleton != NULL) {
        printf("Singleton Value: %d\n", singleton->value);
    }

    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        if (i % 2 == 0) {
            shapes[i] = CreateCircle();
        } else {
            shapes[i] = CreateRectangle();
        }
    }

    for (int i = 0; i < 5; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}