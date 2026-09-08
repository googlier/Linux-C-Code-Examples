#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
    int (*increment)(void*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.value == 0) {
        instance.increment = &increment;
    }
    return &instance;
}

int increment(void* obj) {
    Singleton* instance = (Singleton*)obj;
    instance->value++;
    return instance->value;
}

// Strategy design pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * 2;
}

int strategyB(int x) {
    return x + 5;
}

void executeStrategy(Strategy* strategy, int x) {
    printf("%d\n", strategy->execute(x));
}

int main() {
    srand(time(0));

    // Singleton usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->increment(singletonInstance));

    // Strategy usage
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    int x = rand() % 10;
    printf("Random number: %d\n", x);
    executeStrategy(&strategies[rand() % 2], x);

    return 0;
}