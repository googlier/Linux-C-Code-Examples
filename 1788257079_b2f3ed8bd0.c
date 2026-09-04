#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int created = 0;
    if (created < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        created++;
    }
    return instance;
}

void destroyInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(0));
    Singleton* instance1 = getInstance();
    printf("Instance 1 data: %d\n", instance1->data);

    Singleton* instance2 = getInstance();
    printf("Instance 2 data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Singleton Pattern works!\n");
    }

    destroyInstance(instance1);
    return 0;
}