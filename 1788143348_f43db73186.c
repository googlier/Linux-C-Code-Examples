```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int *instance;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;

    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
        instance->instance_count = 1;
    } else if (instance != NULL && instance_count < MAX_INSTANCES) {
        instance->data = value;
        instance->instance_count++;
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
    srand(time(NULL));

    int value = rand() % 100;
    Singleton* instance = getInstance(value);
    printf("Singleton Instance Data: %d\n", instance->data);

    value = rand() % 100;
    instance = getInstance(value);
    printf("Singleton Instance Data: %d\n", instance->data);

    destroyInstance();

    return 0;
}
```