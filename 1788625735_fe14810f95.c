#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton*

INSTANCE getInstance() {
    static INSTANCE instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE)malloc(sizeof(INSTANCE));
        srand(time(NULL));
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape base;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape base;
    int width;
    int height;
} Rectangle;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing Circle with radius %d\n", circle->radius);
}

void drawRectangle(Shape* shape) {
    Rectangle* rectangle = (Rectangle*)shape;
    printf("Drawing Rectangle with width %d and height %d\n", rectangle->width, rectangle->height);
}

Shape* createShape(int type) {
    if (type == 1) {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        ((Circle*)circle)->base.draw = drawCircle;
        ((Circle*)circle)->radius = rand() % 10 + 1;
        return (Shape*)circle;
    } else if (type == 2) {
        Shape* rectangle = (Shape*)malloc(sizeof(Rectangle));
        ((Rectangle*)rectangle)->base.draw = drawRectangle;
        ((Rectangle*)rectangle)->width = rand() % 10 + 1;
        ((Rectangle*)rectangle)->height = rand() % 10 + 1;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    INSTANCE singleton = getInstance();
    int numShapes = rand() % 5 + 1;
    Shape* shapes[numShapes];

    for (int i = 0; i < numShapes; i++) {
        int type = rand() % 2 + 1;
        shapes[i] = createShape(type);
    }

    for (int i = 0; i < numShapes; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < numShapes; i++) {
        free(shapes[i]);
    }

    return 0;
}