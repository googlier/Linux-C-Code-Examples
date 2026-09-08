#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)();
} Circle;

typedef struct Rectangle {
    Shape shape;
    void (*draw)();
} Rectangle;

Shape* createShape(char* type) {
    if (strcmp(type, "Circle") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = (void*)circle->draw;
        return (Shape*)circle;
    } else if (strcmp(type, "Rectangle") == 0) {
        Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->shape.draw = (void*)rectangle->draw;
        return (Shape*)rectangle;
    }
    return NULL;
}

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Usage
    Shape* shape = createShape("Circle");
    if (shape != NULL) {
        ((Circle*)shape)->draw();
        free(shape);
    }

    shape = createShape("Rectangle");
    if (shape != NULL) {
        ((Rectangle*)shape)->draw();
        free(shape);
    }

    return 0;
}