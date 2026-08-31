#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a thread-safe singleton class for managing a shared resource

typedef struct {
    int value;
} SharedResource;

typedef struct {
    SharedResource *resource;
} Singleton;

Singleton *get_instance() {
    static Singleton instance = {NULL};
    if (instance.resource == NULL) {
        instance.resource = (SharedResource *)malloc(sizeof(SharedResource));
        instance.resource->value = 0;
    }
    return &instance;
}

void increment_value() {
    Singleton *instance = get_instance();
    __sync_fetch_and_add(&instance->resource->value, 1);
}

int get_value() {
    Singleton *instance = get_instance();
    return instance->resource->value;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        increment_value();
    }

    printf("Final value: %d\n", get_value());

    return 0;
}