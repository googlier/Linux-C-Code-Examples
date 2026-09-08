#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* instances[MAX_INSTANCES] = {NULL};

void* Singleton_get_instance() {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    if (instances[instance_count] == NULL) {
        instances[instance_count] = malloc(sizeof(int));
        * (int*)instances[instance_count] = rand() % 100;
        instance_count++;
    }
    return instances[instance_count - 1];
}

int main() {
    srand(time(NULL));
    void* instance1 = Singleton_get_instance();
    void* instance2 = Singleton_get_instance();
    printf("Instance 1: %d\n", *(int*)instance1);
    printf("Instance 2: %d\n", *(int*)instance2);
    if (instance1 == instance2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }
    return 0;
}