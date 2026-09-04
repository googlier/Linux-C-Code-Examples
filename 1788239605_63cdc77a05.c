#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    for (int i = 0; i < MAX_INSTANCE; i++) {
        printValue();
    }
    return 0;
}