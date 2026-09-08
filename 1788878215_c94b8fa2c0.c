#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Factory Method Design Pattern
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

Shape* createShape(int type) {
    if (type == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (type == 1) {
        Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->shape.draw = drawRectangle;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    int shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}