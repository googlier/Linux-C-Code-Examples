#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int count;
    int instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instances[value] == 0) {
        instance.value = value;
        instance.count = 1;
        instance.instances[value] = 1;
        return &instance;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton* instance = getInstance(value);
    if (instance != NULL) {
        printf("Singleton instance created with value: %d\n", instance->value);
    } else {
        printf("Failed to create Singleton instance\n");
    }

    return 0;
}