#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int first_time = 1;
    if (first_time) {
        instance.data = rand() % 100;
        first_time = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeA(int data) {
    printf("Strategy A: Data doubled: %d\n", data * 2);
}

void executeB(int data) {
    printf("Strategy B: Data squared: %d\n", data * data);
}

void executeC(int data) {
    printf("Strategy C: Data incremented by 10: %d\n", data + 10);
}

// Context Design Pattern
typedef struct {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = {executeA, executeB, executeC};
    int strategyIndex = rand() % 3;

    Context context;
    setStrategy(&context, strategies + strategyIndex);

    executeStrategy(&context, singleton->data);

    return 0;
}