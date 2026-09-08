#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    printValue();
    return 0;
}