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
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Singleton instance reused\n");
        printf("Value: %d\n", singleton1->value);
    } else {
        printf("Error: Multiple instances created\n");
    }

    return 0;
}