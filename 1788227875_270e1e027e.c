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
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

// Context Design Pattern
struct Context {
    Strategy* strategy;
};

void setStrategy(struct Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(struct Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    struct Context context;
    setStrategy(&context, (Strategy*)&strategyA);
    executeStrategy(&context, singleton->data);

    setStrategy(&context, (Strategy*)&strategyB);
    executeStrategy(&context, singleton->data);

    return 0;
}