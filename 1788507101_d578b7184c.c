#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);
    return 0;
}