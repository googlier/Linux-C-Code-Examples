#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
    int (*generateRandomValue)();
} RandomSingleton;

RandomSingleton* getInstance() {
    static RandomSingleton instance;
    if (instance.generateRandomValue == NULL) {
        instance.value = rand() % 100;
        instance.generateRandomValue = &getInstance->value;
    }
    return &instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

void executeStrategy(Strategy *strategy) {
    strategy->execute();
}

// Context Pattern Implementation
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeContext(Context *context) {
    executeStrategy(context->strategy);
}

int main() {
    srand(time(0));

    RandomSingleton *singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);

    Strategy strategy = {singleton->generateRandomValue};
    Context context = {&strategy};
    executeContext(&context);

    return 0;
}