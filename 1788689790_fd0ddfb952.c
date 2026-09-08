#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int* instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = (int*)malloc(sizeof(int));
        *instance->instance_count = 0;
    }
    (*instance->instance_count)++;
    return instance;
}

void destroyInstance() {
    Singleton* instance = getInstance();
    if (*instance->instance_count == MAX_INSTANCE) {
        free(instance->instance_count);
        free(instance);
        instance = NULL;
    } else {
        (*instance->instance_count)--;
    }
}

void setData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    setData(random_value);
    printf("Random Value: %d\n", getData());
    destroyInstance();
    return 0;
}