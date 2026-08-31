```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
    int *data;
} Singleton;

Singleton *get_singleton_instance(int initial_value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->instance_count = 0;
        instance->data = NULL;
    }
    if (instance->instance_count >= MAX_INSTANCES) {
        fprintf(stderr, "Cannot create more instances\n");
        exit(1);
    }
    if (instance->data == NULL) {
        instance->data = (int *)malloc(sizeof(int));
    }
    *instance->data = initial_value;
    instance->instance_count++;
    return instance;
}

void free_singleton_instance(Singleton *instance) {
    if (instance->data != NULL) {
        free(instance->data);
    }
    free(instance);
}

int main() {
    srand(time(NULL));

    int initial_value = rand() % 100;
    Singleton *singleton = get_singleton_instance(initial_value);

    printf("Initial value: %d\n", *singleton->data);

    *singleton->data = rand() % 100;
    printf("Updated value: %d\n", *singleton->data);

    free_singleton_instance(singleton);

    return 0;
}
```