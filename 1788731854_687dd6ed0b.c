#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeA(int num) {
    printf("Executing Strategy A with value: %d\n", num * 2);
}

void executeB(int num) {
    printf("Executing Strategy B with value: %d\n", num + 10);
}

Strategy strategies[] = {
    {executeA},
    {executeB}
};

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int num) {
    return &strategies[0];
}

Strategy* createStrategyB(int num) {
    return &strategies[1];
}

Factory factory = {
    .createStrategy = createStrategyA
};

void setStrategyFactory(Factory* f) {
    factory.createStrategy = f->createStrategy;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int num = singleton->value;

    printf("Singleton Value: %d\n", num);

    Strategy* strategy = factory.createStrategy(num);
    strategy->execute(num);

    setStrategyFactory(&(Factory){.createStrategy = createStrategyB});
    strategy = factory.createStrategy(num);
    strategy->execute(num);

    return 0;
}