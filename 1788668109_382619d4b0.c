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
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    switch (type) {
        case TYPE_A:
            shape->draw = drawCircle;
            break;
        case TYPE_B:
            shape->draw = drawSquare;
            break;
        default:
            shape->draw = NULL;
            break;
    }
    return shape;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void*);
} Strategy;

void strategyA(void* data) {
    printf("Executing Strategy A\n");
}

void strategyB(void* data) {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    ShapeType shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    shape->draw(shape);

    // Strategy Pattern Usage
    int strategyChoice = rand() % 2;
    Strategy* strategy = getStrategy(strategyChoice);
    strategy->execute(NULL);

    return 0;
}