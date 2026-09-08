#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* SingletonGetInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL && instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance_count = 1;
    } else if (instance != NULL) {
        instance->value += value;
        instance->instance_count++;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    Singleton* singleton = SingletonGetInstance(random_value);
    printf("Singleton Value: %d\n", singleton->value);
    printf("Instance Count: %d\n", singleton->instance_count);
    return 0;
}