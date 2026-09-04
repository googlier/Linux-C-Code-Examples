#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE;
    return &instance;
}

// Strategy Design Pattern

typedef struct {
    void (*execute)(int*);
} Strategy;

void add(int* num) {
    *num += 5;
}

void subtract(int* num) {
    *num -= 3;
}

void multiply(int* num) {
    *num *= 2;
}

Strategy strategies[] = {
    {add},
    {subtract},
    {multiply}
};

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    int num = instance->value;
    Strategy* strategy = &strategies[rand() % 3];
    strategy->execute(&num);

    printf("Result after Strategy: %d\n", num);

    return 0;
}