#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
    struct Singleton* instances[MAX_INSTANCES];
    int count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.value = value;
    instance.count = 0;
    return &instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Random Value: %d\n", singleton->value);
    return 0;
}