#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += arr[i];
    }

    Singleton* singleton = getInstance();
    printf("Sum: %d\n", sum);
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}