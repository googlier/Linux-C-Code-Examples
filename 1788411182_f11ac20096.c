#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    char data[100];
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(char* data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        strcpy(instance->data, data);
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawCircle;
    } else if (strcmp(shapeType, "square") == 0) {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawSquare;
    }
    return NULL;
}

int main() {
    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance("Hello, Singleton!");
    printf("Singleton Data: %s\n", singletonInstance->data);

    // Factory Pattern Usage
    Shape* circle = createShape("circle");
    if (circle != NULL) {
        circle->draw(circle);
    }

    Shape* square = createShape("square");
    if (square != NULL) {
        square->draw(square);
    }

    return 0;
}