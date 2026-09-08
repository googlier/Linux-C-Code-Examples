#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(struct Context*, Strategy*);
    void (*executeStrategy)(struct Context*);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->strategy->data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Method Pattern
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);

    // Strategy Pattern
    Context context;
    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};
    setStrategy(&context, &strategyAInstance);
    context.strategy->execute = strategyA;
    context.strategy->data = singletonInstance->data;
    executeStrategy(&context);

    setStrategy(&context, &strategyBInstance);
    context.strategy->execute = strategyB;
    context.strategy->data = singletonInstance->data;
    executeStrategy(&context);

    return 0;
}