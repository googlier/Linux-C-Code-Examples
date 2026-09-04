#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int *instance = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (int*)malloc(sizeof(int));
            *instance = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(0));
    int *instance1 = getInstance();
    printf("Instance 1: %d\n", *instance1);
    int *instance2 = getInstance();
    printf("Instance 2: %d\n", *instance2);
    if (instance1 == instance2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    destroyInstance();
    return 0;
}