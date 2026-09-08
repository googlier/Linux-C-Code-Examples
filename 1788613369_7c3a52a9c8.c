#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton*)malloc(sizeof(Singleton));
            instance[count]->data = rand() % 100;
        }
        count++;
        return instance[count - 1];
    }
    return NULL;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 'S') {
        return (Shape*)malloc(sizeof(Shape));
    }
    return NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(char type) {
    if (type == 'A') {
        return (Strategy*)malloc(sizeof(Strategy));
    } else if (type == 'B') {
        return (Strategy*)malloc(sizeof(Strategy));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape* shape = createShape('C');
    shape->draw = drawCircle;
    shape->draw();

    Strategy* strategy = getStrategy('A');
    strategy->execute = strategyA;
    strategy->execute();

    free(shape);
    free(strategy);

    return 0;
}