#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_INSTANCE_NAME "SingletonInstance"

typedef struct Singleton {
    char name[100];
    int value;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};

Singleton* getInstance(const char* name, int value) {
    for (int i = 0; i < MAX_INSTANCES; ++i) {
        if (instances[i] != NULL && strcmp(instances[i]->name, name) == 0) {
            return instances[i];
        }
    }
    for (int i = 0; i < MAX_INSTANCES; ++i) {
        if (instances[i] == NULL) {
            instances[i] = (Singleton*)malloc(sizeof(Singleton));
            strcpy(instances[i]->name, name);
            instances[i]->value = value;
            return instances[i];
        }
    }
    return NULL;
}

void freeInstance(const char* name) {
    for (int i = 0; i < MAX_INSTANCES; ++i) {
        if (instances[i] != NULL && strcmp(instances[i]->name, name) == 0) {
            free(instances[i]);
            instances[i] = NULL;
            return;
        }
    }
}

int main() {
    Singleton* instance1 = getInstance(MAX_INSTANCE_NAME, 42);
    printf("Instance 1 Value: %d\n", instance1->value);

    Singleton* instance2 = getInstance(MAX_INSTANCE_NAME, 100);
    printf("Instance 2 Value: %d\n", instance2->value);

    freeInstance(MAX_INSTANCE_NAME);

    return 0;
}