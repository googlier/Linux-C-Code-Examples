#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* singleton_instance = NULL;

void* get_singleton_instance() {
    if (instance_count < MAX_INSTANCES) {
        singleton_instance = malloc(sizeof(int));
        * (int*)singleton_instance = rand();
        instance_count++;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));

    void* instance1 = get_singleton_instance();
    void* instance2 = get_singleton_instance();

    if (instance1 == instance2) {
        printf("Singleton pattern works! Instance value: %d\n", *(int*)instance1);
    } else {
        printf("Singleton pattern failed!\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}