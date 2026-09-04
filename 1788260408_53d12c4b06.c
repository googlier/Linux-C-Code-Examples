#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* get_instance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.data = rand();
        instance.instance_count++;
    }
    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance1 = get_instance();
    Singleton* instance2 = get_instance();

    printf("Data in instance1: %d\n", instance1->data);
    printf("Data in instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Singleton pattern works correctly.\n");
    } else {
        printf("Singleton pattern failed.\n");
    }

    return 0;
}