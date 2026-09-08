#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.instance_count = 0;
        initialized = 1;
    }

    if (instance.instance_count >= MAX_INSTANCES) {
        fprintf(stderr, "Too many instances created\n");
        exit(EXIT_FAILURE);
    }

    instance.instance_count++;
    instance.data = rand() % 100;
    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* instance = SingletonGetInstance();
    printf("Random Data: %d\n", instance->data);

    return 0;
}