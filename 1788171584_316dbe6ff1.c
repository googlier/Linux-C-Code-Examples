#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory factory = {
    .create = getInstance
};

int main() {
    srand(time(NULL));
    Singleton* instance = factory.create();
    printf("Random Value: %d\n", instance->value);
    return 0;
}