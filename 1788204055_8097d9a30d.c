#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct {
    int id;
    int *data;
} Singleton;

Singleton *get_instance() {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    if (instance[INSTANCE_ID] == NULL) {
        instance[INSTANCE_ID] = (Singleton *)malloc(sizeof(Singleton));
        instance[INSTANCE_ID]->id = INSTANCE_ID;
        instance[INSTANCE_ID]->data = (int *)malloc(sizeof(int));
        *instance[INSTANCE_ID]->data = rand() % 100;
    }
    return instance[INSTANCE_ID];
}

int main() {
    srand(time(NULL));
    Singleton *singleton = get_instance();
    printf("Singleton instance ID: %d, Data: %d\n", singleton->id, *singleton->data);
    return 0;
}