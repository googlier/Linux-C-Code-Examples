#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int value) {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = value;
            instance_count++;
        } else {
            instance->data = value;
        }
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
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Data: %d\n", singletonInstance->data);

    destroyInstance();

    return 0;
}