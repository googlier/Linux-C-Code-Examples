#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern Implementation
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
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape *shape = createShape('C');
    shape->draw();

    shape = createShape('R');
    shape->draw();

    free(shape);
    free(singleton);

    return 0;
}