#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_MAX 5

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instances[INSTANCE_MAX] = {NULL};
static int instance_count = 0;

Singleton* get_instance(int id) {
    if (id < 0 || id >= INSTANCE_MAX) return NULL;
    if (instances[id] == NULL) {
        instances[id] = (Singleton*)malloc(sizeof(Singleton));
        instances[id]->data = rand() % 100;
        instance_count++;
    }
    return instances[id];
}

void destroy_instances() {
    for (int i = 0; i < instance_count; i++) {
        if (instances[i] != NULL) {
            free(instances[i]);
            instances[i] = NULL;
        }
    }
    instance_count = 0;
}

// Problem: Generate a random number and store it in a singleton instance. 
// Then, create multiple instances and print their data.

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Singleton* instance = get_instance(i % INSTANCE_MAX);
        printf("Instance %d: Data = %d\n", i, instance->data);
    }

    destroy_instances();

    return 0;
}