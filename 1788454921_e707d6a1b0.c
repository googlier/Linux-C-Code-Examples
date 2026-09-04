#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int *instance_count;
} Singleton;

Singleton *getInstance(int *instance_count) {
    static Singleton instance;
    if (*instance_count < MAX_INSTANCE) {
        instance.value = rand() % 100;
        (*instance_count)++;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    int instance_count = 0;

    Singleton *singleton = getInstance(&instance_count);
    printf("Singleton Value: %d\n", singleton->value);

    if (instance_count == MAX_INSTANCE) {
        printf("Singleton Pattern Working!\n");
    }

    return 0;
}