#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        srand(time(0));
        instance.value = rand() % MAX_VALUE;
    }
    return &instance;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}