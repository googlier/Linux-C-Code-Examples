#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
    int* data;
} Singleton;

Singleton* get_instance() {
    static Singleton instance = {0, NULL};
    if (instance.instance_count >= MAX_INSTANCES) {
        printf("Cannot create more instances\n");
        return NULL;
    }
    instance.instance_count++;
    instance.data = malloc(10 * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        instance.data[i] = rand() % 100;
    }
    return &instance;
}

void free_instance(Singleton* instance) {
    if (instance) {
        free(instance->data);
        instance->instance_count--;
    }
}

// Problem: Implement a function to find the maximum element in a dynamic array using the Singleton pattern

int find_max(Singleton* instance) {
    if (!instance || !instance->data) {
        return -1;
    }
    int max = instance->data[0];
    for (int i = 1; i < 10; i++) {
        if (instance->data[i] > max) {
            max = instance->data[i];
        }
    }
    return max;
}

int main() {
    Singleton* singleton = get_instance();
    if (singleton) {
        printf("Max element: %d\n", find_max(singleton));
        free_instance(singleton);
    }
    return 0;
}