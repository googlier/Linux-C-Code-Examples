#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        srand(time(NULL));
        instance.value = rand() % MAX_VALUE;
    }
    return &instance;
}

int main() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
    return 0;
}