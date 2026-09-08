#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count >= MAX_INSTANCES) {
        printf("Cannot create more than %d instances\n", MAX_INSTANCES);
        return NULL;
    }
    if (instances[instance_count] == NULL) {
        instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
    }
    instances[instance_count]->data = data;
    return instances[instance_count++];
}

void freeInstance() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* instance = getInstance(data);
    if (instance != NULL) {
        printf("Singleton instance created with data: %d\n", instance->data);
    }
    freeInstance();
    return 0;
}