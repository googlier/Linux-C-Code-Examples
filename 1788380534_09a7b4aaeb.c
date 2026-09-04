#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_NAME "SingletonInstance"

typedef struct Singleton {
    int data;
} Singleton;

static Singleton *instance = NULL;

Singleton* getSingletonInstance(int data) {
    if (instance == NULL && strlen(INSTANCE_NAME) > 0 && data >= 0) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void deleteSingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    int data = rand() % 100;
    Singleton* singletonInstance = getSingletonInstance(data);
    if (singletonInstance != NULL) {
        printf("Singleton Instance Data: %d\n", singletonInstance->data);
        deleteSingletonInstance();
    } else {
        printf("Singleton Instance not created\n");
    }
    return 0;
}