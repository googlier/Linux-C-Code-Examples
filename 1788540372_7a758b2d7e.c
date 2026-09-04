#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    struct Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {{strategyA}, {strategyB}};
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], randomValue);

    free(singleton);
    return 0;
}