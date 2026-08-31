```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE \
    static Singleton* instance = NULL; \
    if (instance == NULL) { \
        instance = (Singleton*)malloc(sizeof(Singleton)); \
        if (instance != NULL) { \
            instance->data = rand(); \
        } \
    } \
    instance

typedef struct {
    int data;
} Singleton;

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void StrategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(void);
} Factory;

Strategy* FactoryA(void) {
    return (Strategy*)StrategyA;
}

Strategy* FactoryB(void) {
    return (Strategy*)StrategyB;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = GET_INSTANCE;
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern Usage
    Factory* factories[2] = {FactoryA, FactoryB};
    Strategy* strategy = factories[rand() % 2]();
    strategy->execute(10);

    return 0;
}
```