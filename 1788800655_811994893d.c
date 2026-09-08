#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
        return instance;
    } else {
        printf("Too many instances\n");
        exit(1);
    }
}

void freeInstance(Singleton* instance) {
    if (instance != NULL) {
        free(instance);
        instance_count--;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);
    freeInstance(instance);
    return 0;
}