#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 1000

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
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int sum = 0;
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        sum += rand() % 100;
    }
    printf("Sum of Random Numbers: %d\n", sum);

    return 0;
}