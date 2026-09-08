#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char shapeType) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (shapeType == 'C') {
        shape->draw = drawCircle;
    } else if (shapeType == 'S') {
        shape->draw = drawSquare;
    }
    return shape;
}

// Strategy Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->operation(data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);

    // Strategy Pattern Usage
    Strategy* strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    executeStrategy(strategy, 100);

    return 0;
}