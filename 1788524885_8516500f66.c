#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.data = rand();
        instance.count = 1;
        initialized = 1;
    } else {
        instance.count++;
    }

    return &instance;
}

int main() {
    Singleton* instance = getInstance();
    printf("Data: %d, Count: %d\n", instance->data, instance->count);
    return 0;
}