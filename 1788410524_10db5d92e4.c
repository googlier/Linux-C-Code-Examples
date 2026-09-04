#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* get_instance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
        instance_count++;
    }

    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = get_instance();
    Singleton* instance2 = get_instance();

    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    free(instance1);

    return 0;
}