#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

void* SingletonCreate(void) {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        return (void*)1;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void StrategyA(void) {
    printf("Executing Strategy A\n");
}

void StrategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { {StrategyA}, {StrategyB} };

void ExecuteStrategy(int index) {
    if (index >= 0 && index < 2) {
        strategies[index].execute();
    }
}

int main() {
    srand(time(0));
    void* instance = SingletonCreate();
    if (instance != NULL) {
        int strategy_index = rand() % 2;
        ExecuteStrategy(strategy_index);
    } else {
        printf("Cannot create more than one instance\n");
    }
    return 0;
}