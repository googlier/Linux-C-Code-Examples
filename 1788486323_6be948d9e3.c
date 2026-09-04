#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_MAX 5

typedef struct {
    int value;
} Singleton;

Singleton* instances[INSTANCE_MAX] = { NULL };
int instance_count = 0;

Singleton* SingletonGetInstance() {
    if (instance_count < INSTANCE_MAX) {
        instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        instances[instance_count]->value = rand() % 100;
        instance_count++;
    }
    return instances[rand() % INSTANCE_MAX];
}

void SingletonFreeAll() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

// Problem: Generate and print random numbers using Singleton Design Pattern

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Singleton* instance = SingletonGetInstance();
        printf("Random Number: %d\n", instance->value);
    }

    SingletonFreeAll();

    return 0;
}