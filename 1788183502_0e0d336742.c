#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = val;
    }
    return instance.instance;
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

Shape* createShape(char type) {
    if (type == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (type == 'S') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num);
}

Strategy* getStrategy(char type) {
    if (type == 'A') {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (type == 'B') {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);

    char shapeType = 'C' + rand() % 2;
    Shape* shape = createShape(shapeType);
    shape->draw();

    char strategyType = 'A' + rand() % 2;
    Strategy* strategy = getStrategy(strategyType);
    strategy->execute(randomValue);

    return 0;
}