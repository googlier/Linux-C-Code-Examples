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
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Rectangle {
    void (*draw)(void);
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Circle *circle = (Circle*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return (Shape*)circle;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Rectangle *rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->draw = drawRectangle;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape* shape = createShape("circle");
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    shape = createShape("rectangle");
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}