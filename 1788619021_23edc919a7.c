#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL && instance->instance_count < MAX_INSTANCES) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(100 * sizeof(int));
        instance->size = 0;
        instance->instance_count = 1;
    }
    return instance;
}

void addData(int value) {
    Singleton *instance = getInstance();
    if (instance->size < 100) {
        instance->data[instance->size++] = value;
    }
}

int getData(int index) {
    Singleton *instance = getInstance();
    if (index >= 0 && index < instance->size) {
        return instance->data[index];
    }
    return -1;
}

void destroyInstance() {
    Singleton *instance = getInstance();
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    destroyInstance();

    return 0;
}