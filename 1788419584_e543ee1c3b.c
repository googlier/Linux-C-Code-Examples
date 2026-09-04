#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = { NULL };
    int id = rand() % MAX_INSTANCES;
    if (instance[id] == NULL) {
        instance[id] = (Singleton*)malloc(sizeof(Singleton));
        instance[id]->data = rand();
        instance[id]->count = 1;
    } else {
        instance[id]->count++;
    }
    return instance[id];
}

void printInstance(Singleton* instance) {
    printf("Data: %d, Count: %d\n", instance->data, instance->count);
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    Singleton* instance3 = getInstance();

    printInstance(instance1);
    printInstance(instance2);
    printInstance(instance3);

    return 0;
}