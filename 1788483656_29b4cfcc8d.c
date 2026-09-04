#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
} Shape;

typedef struct {
    Shape* shape;
} ShapeFactory;

Shape* createShape(int type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->type = type;
    return shape;
}

ShapeFactory* getFactoryInstance() {
    static ShapeFactory* factory = NULL;
    if (factory == NULL) {
        factory = (ShapeFactory*)malloc(sizeof(ShapeFactory));
    }
    return factory;
}

// Strategy Design Pattern
typedef struct {
    void (*draw)(int);
} DrawStrategy;

void drawCircle(int size) {
    printf("Drawing Circle of size %d\n", size);
}

void drawSquare(int size) {
    printf("Drawing Square of size %d\n", size);
}

DrawStrategy getStrategy(int type) {
    DrawStrategy strategy;
    if (type == 1) {
        strategy.draw = drawCircle;
    } else {
        strategy.draw = drawSquare;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory
    ShapeFactory* factory = getFactoryInstance();
    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    printf("Shape Type: %d\n", shape->type);

    // Strategy
    DrawStrategy strategy = getStrategy(shape->type);
    strategy.draw(shape->type);

    free(singleton);
    free(shape);
    free(factory);

    return 0;
}