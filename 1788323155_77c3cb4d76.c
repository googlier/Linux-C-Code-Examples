#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int *instances[MAX_INSTANCES];
    int count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->count = 1;
        instance->instances[0] = &instance->value;
    } else {
        int i;
        for (i = 0; i < instance->count; i++) {
            if (*(instance->instances[i]) == value) {
                return instance;
            }
        }
        if (instance->count < MAX_INSTANCES) {
            instance->instances[instance->count++] = &instance->value;
        }
    }
    return instance;
}

void printSingletonValue() {
    Singleton *instance = getInstance(rand() % 100);
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        printSingletonValue();
    }
    return 0;
}