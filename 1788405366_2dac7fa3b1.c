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

void useSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    useSingleton();
    return 0;
}