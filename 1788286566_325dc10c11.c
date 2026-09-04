#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *singletonInstance = NULL;

struct Singleton* getInstance(int newData) {
    if (singletonInstance == NULL) {
        singletonInstance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singletonInstance->data = newData;
        singletonInstance->instance = singletonInstance;
    } else {
        singletonInstance->data = newData;
    }
    return singletonInstance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    // Using Singleton
    getInstance(10);
    getInstance(20);
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Using Factory Method
    Shape* circle = createShape("circle");
    Shape* square = createShape("square");

    if (circle != NULL) {
        circle->draw();
        free(circle);
    }

    if (square != NULL) {
        square->draw();
        free(square);
    }

    return 0;
}