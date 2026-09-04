#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance.data = rand() % 100;
        count++;
    }
    return &instance;
}

// Strategy design pattern implementation
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1(void) {
    Singleton* singleton = getInstance();
    printf("Executing Strategy 1 with data: %d\n", singleton->data);
}

void strategy2(void) {
    Singleton* singleton = getInstance();
    printf("Executing Strategy 2 with data: %d\n", singleton->data);
}

Strategy strategies[] = { {strategy1}, {strategy2} };

// Context design pattern implementation
typedef struct Context {
    Strategy* strategy;
} Context;

void contextExecute(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Context context;
    int choice = rand() % 2;
    context.strategy = &strategies[choice];

    contextExecute(&context);

    return 0;
}