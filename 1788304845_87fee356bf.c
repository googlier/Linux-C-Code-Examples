#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void addOne(int value) {
    printf("%d + 1 = %d\n", value, value + 1);
}

void subtractOne(int value) {
    printf("%d - 1 = %d\n", value, value - 1);
}

Strategy strategies[] = { {addOne}, {subtractOne} };
int strategyIndex = rand() % 2;

// Factory Pattern
typedef struct {
    Singleton* (*createSingleton)();
} Factory;

Factory* getFactory() {
    static Factory factory = {getInstance};
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory();
    Singleton* singleton = factory->createSingleton();

    int randomValue = singleton->value;
    printf("Random Value: %d\n", randomValue);

    Strategy* strategy = &strategies[strategyIndex];
    strategy->execute(randomValue);

    return 0;
}