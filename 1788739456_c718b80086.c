#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef void (*Operation)(int);

void add(int value) {
    getInstance()->value += value;
}

void subtract(int value) {
    getInstance()->value -= value;
}

Operation operations[] = {add, subtract};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int value = rand() % 100;

    getInstance()->value = 0;
    operations[choice](value);

    printf("Result: %d\n", getInstance()->value);

    return 0;
}