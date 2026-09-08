#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* singleton_instances[MAX_INSTANCES];

Singleton* get_singleton() {
    static int created = 0;
    if (created < MAX_INSTANCES) {
        if (singleton_instances[created] == NULL) {
            singleton_instances[created] = (Singleton*)malloc(sizeof(Singleton));
            singleton_instances[created]->data = rand() % 100;
            singleton_instances[created]->count = 1;
        } else {
            singleton_instances[created]->count++;
        }
        created++;
    }
    return singleton_instances[created-1];
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = get_singleton();
    Singleton* instance2 = get_singleton();

    printf("Instance 1 data: %d, count: %d\n", instance1->data, instance1->count);
    printf("Instance 2 data: %d, count: %d\n", instance2->data, instance2->count);

    return 0;
}