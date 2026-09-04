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
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % MAX_VALUE;
        initialized = 1;
    }
    return &instance;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);
    return 0;
}