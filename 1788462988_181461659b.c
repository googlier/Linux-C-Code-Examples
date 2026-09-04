#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    printf("Singleton Value: %d\n", instance1->value);
    printf("Singleton Value: %d\n", instance2->value);
    printf("Both instances hold the same value: %s\n", instance1->value == instance2->value ? "Yes" : "No");
    return 0;
}