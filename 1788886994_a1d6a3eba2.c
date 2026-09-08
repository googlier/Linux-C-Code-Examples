#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
static int instance_count = 0;
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (instance_count >= MAX_INSTANCE) {
        printf("Error: Maximum instance limit reached\n");
        return NULL;
    }
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % 100;
        instance_count++;
    }
    return singleton_instance;
}

void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(0));

    // Test Singleton Pattern
    int* instance1 = get_singleton_instance();
    printf("Instance 1: %d\n", *instance1);

    int* instance2 = get_singleton_instance();
    printf("Instance 2: %d\n", *instance2);

    // Free Singleton Instance
    free_singleton_instance();

    // Test again
    int* instance3 = get_singleton_instance();
    printf("Instance 3: %d\n", *instance3);

    return 0;
}