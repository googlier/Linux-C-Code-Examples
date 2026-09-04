#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(sizeof(int) * MAX_INSTANCES);
        instance->size = 0;
    }
    return instance;
}

void addData(int value) {
    if (instance->size < MAX_INSTANCES) {
        instance->data[instance->size++] = value;
    } else {
        printf("Cannot add more data\n");
    }
}

int getData(int index) {
    if (index >= 0 && index < instance->size) {
        return instance->data[index];
    } else {
        printf("Invalid index\n");
        return -1;
    }
}

void freeSingleton() {
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();

    int randomValue = rand() % 100;
    addData(randomValue);

    printf("Random value added to singleton: %d\n", getData(0));

    freeSingleton();

    return 0;
}