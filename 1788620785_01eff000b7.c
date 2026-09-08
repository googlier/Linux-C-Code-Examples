#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int created = 0;
    int index = 0;

    if (!created) {
        for (; index < MAX_INSTANCES; ++index) {
            instances[index].instance_count = 1;
            instances[index].data = rand() % 100;
        }
        created = 1;
    } else {
        index = rand() % MAX_INSTANCES;
        instances[index].instance_count++;
    }

    return &instances[index];
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getSingletonInstance();
    Singleton* instance2 = getSingletonInstance();

    printf("Instance 1 data: %d, Instance 1 count: %d\n", instance1->data, instance1->instance_count);
    printf("Instance 2 data: %d, Instance 2 count: %d\n", instance2->data, instance2->instance_count);

    return 0;
}