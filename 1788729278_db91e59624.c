#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance.data = (int *)malloc(10 * sizeof(int));
        instance.size = 10;
        instance_count++;
    }
    return &instance;
}

void SingletonFree() {
    Singleton *instance = SingletonGetInstance();
    free(instance->data);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = SingletonGetInstance();
    for (int i = 0; i < singleton->size; i++) {
        singleton->data[i] = rand() % 100;
    }
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    SingletonFree();
    return 0;
}