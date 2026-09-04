#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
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
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    Shape shape;
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char type) {
    if (type == 'c') {
        static Circle circle = {{&Circle::draw}};
        return (Shape*)&circle;
    } else if (type == 's') {
        static Square square = {{&Square::draw}};
        return (Shape*)&square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct AddStrategy {
    Strategy strategy;
    void execute(int num) {
        printf("Adding: %d\n", num);
    }
} AddStrategy;

typedef struct SubtractStrategy {
    Strategy strategy;
    void execute(int num) {
        printf("Subtracting: %d\n", num);
    }
} SubtractStrategy;

void executeStrategy(Strategy *strategy, int num) {
    strategy->execute(num);
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory
    Shape* shape = createShape('c');
    shape->draw();

    shape = createShape('s');
    shape->draw();

    // Strategy
    Strategy *strategy = (rand() % 2 == 0) ? (Strategy*)malloc(sizeof(AddStrategy)) : (Strategy*)malloc(sizeof(SubtractStrategy));
    executeStrategy(strategy, rand() % 10);

    free(strategy);

    return 0;
}