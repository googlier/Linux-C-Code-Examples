#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = rand() % 100;
        instance[0]->instanceCount = 1;
    } else {
        instance[0]->instanceCount++;
    }
    return instance[0];
}

void destroyInstance() {
    if (getInstance()->instanceCount == 1) {
        free(getInstance());
        getInstance()->instanceCount = 0;
    } else {
        getInstance()->instanceCount--;
    }
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    printf("Instance 1 Data: %d\n", s1->data);
    Singleton* s2 = getInstance();
    printf("Instance 2 Data: %d\n", s2->data);
    printf("Instance 1 Count: %d\n", s1->instanceCount);
    printf("Instance 2 Count: %d\n", s2->instanceCount);
    destroyInstance();
    printf("Instance 2 Count after destroy: %d\n", s2->instanceCount);
    destroyInstance();
    printf("Instance 2 Count after second destroy: %d\n", s2->instanceCount);
    return 0;
}