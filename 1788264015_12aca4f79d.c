#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawRectangle() {
    printf("Drawing a Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Shape* rectangle = (Shape*)malloc(sizeof(Shape));
        rectangle->draw = drawRectangle;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    Shape* shapes[2];
    shapes[0] = createShape("circle");
    shapes[1] = createShape("rectangle");

    for (int i = 0; i < 2; i++) {
        shapes[i]->draw();
        free(shapes[i]);
    }

    return 0;
}