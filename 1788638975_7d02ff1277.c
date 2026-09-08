#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    Singleton* mySingleton = getInstance();
    printf("Singleton data: %d\n", mySingleton->data);

    freeInstance();
    return 0;
}