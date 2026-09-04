#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(type) ((type*)singleton_get_instance(sizeof(type)))

typedef struct {
    void* (*create)();
    void (*destroy)();
    void* (*get_instance)(size_t size);
} Singleton;

Singleton* singleton_instance = NULL;

void* singleton_get_instance(size_t size) {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(size);
        singleton_instance->create = NULL;
        singleton_instance->destroy = NULL;
        singleton_instance->get_instance = singleton_get_instance;
    }
    return singleton_instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

Strategy* strategy_add = NULL;
Strategy* strategy_subtract = NULL;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void initialize_strategies() {
    strategy_add = (Strategy*)malloc(sizeof(Strategy));
    strategy_add->execute = add;

    strategy_subtract = (Strategy*)malloc(sizeof(Strategy));
    strategy_subtract->execute = subtract;
}

// Factory Design Pattern
typedef struct {
    Strategy* (*create_strategy)();
} StrategyFactory;

StrategyFactory* strategy_factory = NULL;

Strategy* create_strategy_add() {
    return strategy_add;
}

Strategy* create_strategy_subtract() {
    return strategy_subtract;
}

void initialize_strategy_factory() {
    strategy_factory = (StrategyFactory*)malloc(sizeof(StrategyFactory));
    strategy_factory->create_strategy = create_strategy_add;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    initialize_strategies();
    initialize_strategy_factory();

    Strategy* strategy = choice == 0 ? GET_SINGLETON(Strategy)->create_strategy() : GET_SINGLETON(Strategy)->create_strategy();

    printf("a = %d, b = %d\n", a, b);
    printf("Result = %d\n", strategy->execute(a, b));

    GET_SINGLETON(Strategy)->destroy();
    GET_SINGLETON(StrategyFactory)->destroy();

    return 0;
}