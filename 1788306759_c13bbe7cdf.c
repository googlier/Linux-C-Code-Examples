#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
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

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Shape *circle = malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 'S') {
        Shape *square = malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy* getStrategy(char operation) {
    if (operation == '+') {
        Strategy *addStrategy = malloc(sizeof(Strategy));
        addStrategy->operation = add;
        return addStrategy;
    } else if (operation == '-') {
        Strategy *subtractStrategy = malloc(sizeof(Strategy));
        subtractStrategy->operation = subtract;
        return subtractStrategy;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape* circle = createShape('C');
    circle->draw();

    Strategy* addStrategy = getStrategy('+');
    addStrategy->operation(5, 3);

    free(circle);
    free(addStrategy);

    return 0;
}