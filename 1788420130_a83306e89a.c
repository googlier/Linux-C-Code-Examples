#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*add)(struct Singleton*, int);
    int (*subtract)(struct Singleton*, int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->add = (int (*)(struct Singleton*, int))(&add);
        instance->subtract = (int (*)(struct Singleton*, int))(&subtract);
    }
    return instance;
}

int add(Singleton* s, int value) {
    s->data += value;
    return s->data;
}

int subtract(Singleton* s, int value) {
    s->data -= value;
    return s->data;
}

// Strategy Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add_strategy(int a, int b) {
    return a + b;
}

int subtract_strategy(int a, int b) {
    return a - b;
}

Strategy* get_strategy(char* operation) {
    if (strcmp(operation, "add") == 0) {
        Strategy* s = (Strategy*)malloc(sizeof(Strategy));
        s->operation = add_strategy;
        return s;
    } else if (strcmp(operation, "subtract") == 0) {
        Strategy* s = (Strategy*)malloc(sizeof(Strategy));
        s->operation = subtract_strategy;
        return s;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* operation = (rand() % 2 == 0) ? "add" : "subtract";
    Strategy* strategy = get_strategy(operation);
    int a = rand() % 100, b = rand() % 100;

    int result = strategy->operation(a, b);
    printf("Result: %d\n", result);

    Singleton* singleton = get_instance();
    int singleton_result = singleton->add(singleton, result);
    printf("Singleton Result: %d\n", singleton_result);

    free(strategy);
    free(singleton);

    return 0;
}