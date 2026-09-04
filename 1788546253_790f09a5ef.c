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
        instance.value = rand() % MAX_VALUE;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    return 0;
}