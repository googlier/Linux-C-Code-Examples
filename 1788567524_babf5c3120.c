#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct strategy {
    int (*execute)(int, int);
} strategy_t;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

strategy_t* get_strategy(char* operation) {
    if (strcmp(operation, "add") == 0) {
        static strategy_t add_strategy = { add };
        return &add_strategy;
    } else if (strcmp(operation, "subtract") == 0) {
        static strategy_t subtract_strategy = { subtract };
        return &subtract_strategy;
    } else {
        return NULL;
    }
}

// Factory pattern
typedef struct factory {
    strategy_t* (*create_strategy)(char*);
} factory_t;

factory_t* get_factory() {
    static factory_t factory = { get_strategy };
    return &factory;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    char* operation = (rand() % 2 == 0) ? "add" : "subtract";
    factory_t* factory = get_factory();
    strategy_t* strategy = factory->create_strategy(operation);
    if (strategy) {
        int result = strategy->execute(a, b);
        printf("%d %s %d = %d\n", a, operation, b, result);
    } else {
        printf("Invalid operation\n");
    }
    return 0;
}