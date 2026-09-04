#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int type;
} Shape;

typedef struct {
    Shape shape;
    void (*draw)(Shape*);
} ShapeFactory;

void drawCircle(Shape* shape) {
    printf("Drawing a Circle\n");
}

void drawSquare(Shape* shape) {
    printf("Drawing a Square\n");
}

ShapeFactory createFactory(int type) {
    ShapeFactory factory;
    factory.shape.type = type;
    if (type == 1) {
        factory.draw = drawCircle;
    } else if (type == 2) {
        factory.draw = drawSquare;
    }
    return factory;
}

int main() {
    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = 42;
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    ShapeFactory circleFactory = createFactory(1);
    ShapeFactory squareFactory = createFactory(2);
    circleFactory.draw(&circleFactory.shape);
    squareFactory.draw(&squareFactory.shape);

    return 0;
}