#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if(firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy strategies[] = { { add }, { subtract } };

// Factory Design Pattern
typedef struct {
    Strategy* strategy;
} Operation;

Operation* createOperation(int type) {
    Operation* op = (Operation*)malloc(sizeof(Operation));
    op->strategy = &strategies[type % 2];
    return op;
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Operation* op = createOperation(rand());
    op->strategy->operation(10, 5);

    free(op);
    return 0;
}