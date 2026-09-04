#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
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

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "Square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct DrawingStrategy {
    void (*draw)(Shape*);
} DrawingStrategy;

void drawShape(Shape* shape, DrawingStrategy* strategy) {
    strategy->draw(shape);
}

int main() {
    srand(time(0));
    int val = rand() % 100;
    Singleton* singletonInstance = getInstance(val);
    printf("Singleton Value: %d\n", singletonInstance->value);

    char* shapeType = (rand() % 2 == 0) ? "Circle" : "Square";
    Shape* shape = createShape(shapeType);

    DrawingStrategy strategy;
    strategy.draw = shape->draw;
    drawShape(shape, &strategy);

    free(shape);
    free(singletonInstance);

    return 0;
}