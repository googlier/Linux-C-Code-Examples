#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = { { add }, { subtract } };

void executeStrategy(Strategy strategy, int a, int b) {
    printf("Result: %d\n", strategy.execute(a, b));
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2;
    executeStrategy(strategies[choice], 10, 5);

    return 0;
}