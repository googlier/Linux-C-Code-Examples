#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int instance_count;
    int* data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance_count = 0;
        instance->data = (int*)malloc(sizeof(int) * MAX_INSTANCE);
    }
    return instance;
}

void setData(int index, int value) {
    Singleton* instance = getInstance();
    if (index < MAX_INSTANCE) {
        instance->data[index] = value;
        instance->instance_count++;
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index < MAX_INSTANCE) {
        return instance->data[index];
    }
    return -1;
}

void freeInstance() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    int random_value = rand() % 100;
    setData(0, random_value);

    printf("Random Value: %d\n", getData(0));

    freeInstance();

    return 0;
}