#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Value of singleton1: %d\n", singleton1->value);
    printf("Value of singleton2: %d\n", singleton2->value);

    return 0;
}