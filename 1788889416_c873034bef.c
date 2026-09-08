#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonInstance = NULL;

Singleton* GetSingletonInstance() {
    if (SingletonInstance == NULL) {
        if (MAX_INSTANCES > 0) {
            SingletonInstance = (Singleton*)malloc(sizeof(Singleton));
            SingletonInstance->value = 0;
            MAX_INSTANCES--;
        }
    }
    return SingletonInstance;
}

void SetSingletonValue(int val) {
    if (SingletonInstance != NULL) {
        SingletonInstance->value = val;
    }
}

int GetSingletonValue() {
    if (SingletonInstance != NULL) {
        return SingletonInstance->value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int rand_val = rand() % 100;
    SetSingletonValue(rand_val);
    printf("Singleton Value: %d\n", GetSingletonValue());
    return 0;
}