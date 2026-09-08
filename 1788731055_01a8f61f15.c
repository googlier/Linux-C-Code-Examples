#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton *singleton, int value) {
    singleton->value = value;
}

int getValue(Singleton *singleton) {
    return singleton->value;
}

// Factory Pattern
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

Shape* createCircle(void) {
    Circle *circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square *square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

// Factory Method Pattern
typedef Shape* (*ShapeFactory)(void);

typedef struct ShapeFactoryMethod {
    char *type;
    ShapeFactory factory;
} ShapeFactoryMethod;

ShapeFactoryMethod shapeFactoryMethods[] = {
    {"Circle", createCircle},
    {"Square", createSquare}
};

Shape* createShape(char *type) {
    for (int i = 0; i < 2; i++) {
        if (strcmp(shapeFactoryMethods[i].type, type) == 0) {
            return shapeFactoryMethods[i].factory();
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton *singleton = getInstance(value);
    setValue(singleton, value);
    printf("Singleton Value: %d\n", getValue(singleton));

    char *shapeType = rand() % 2 == 0 ? "Circle" : "Square";
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}