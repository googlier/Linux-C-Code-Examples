#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

void setValue(Singleton *s, int v) {
    s->value = v;
}

int getValue(Singleton *s) {
    return s->value;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char *shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape *shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape *shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    Singleton *s = getInstance();
    setValue(s, 10);
    printf("Singleton Value: %d\n", getValue(s));

    Shape *circle = createShape("CIRCLE");
    circle->draw();

    Shape *square = createShape("SQUARE");
    square->draw();

    free(circle);
    free(square);

    return 0;
}