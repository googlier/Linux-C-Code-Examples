#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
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

Shape* createShape(char type) {
    if (type == 'C') {
        Circle *circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (type == 'R') {
        Rectangle *rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->shape.draw = drawRectangle;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    Shape *shape = NULL;
    if (choice == 0) {
        shape = createShape('C');
    } else {
        shape = createShape('R');
    }

    Singleton *singleton = getInstance();
    singleton->data = choice;

    shape->draw();
    printf("Singleton data: %d\n", singleton->data);

    free(shape);
    free(singleton);

    return 0;
}