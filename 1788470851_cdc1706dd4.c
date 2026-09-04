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
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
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

Shape* createCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategyAObj = {strategyA};
Strategy strategyBObj = {strategyB};

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    int shapeType = rand() % 2;
    Shape* shape = shapeType == 0 ? createCircle() : createSquare();
    shape->draw();
    free(shape);

    // Strategy Pattern Usage
    Strategy* strategy = (rand() % 2 == 0) ? &strategyAObj : &strategyBObj;
    strategy->execute(rand() % 100);

    return 0;
}