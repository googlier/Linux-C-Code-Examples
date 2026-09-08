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

void setValue(Singleton* instance, int val) {
    instance->value = val;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);
    printf("Random Value: %d\n", getValue(singleton));
    return 0;
}