#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* singletonInstance[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int data) {
    if (singletonInstance[0] == NULL) {
        singletonInstance[0] = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance[0]->data = data;
    }
    return singletonInstance[0];
}

void destroyInstance() {
    if (singletonInstance[0] != NULL) {
        free(singletonInstance[0]);
        singletonInstance[0] = NULL;
    }
}

int main() {
    srand(time(0));

    int randomData = rand() % 100;

    Singleton* instance1 = getInstance(randomData);
    Singleton* instance2 = getInstance(0);

    if (instance1 == instance2) {
        printf("Singleton instance is working correctly.\n");
        printf("Data: %d\n", instance1->data);
    } else {
        printf("Singleton pattern is not working.\n");
    }

    destroyInstance();

    return 0;
}