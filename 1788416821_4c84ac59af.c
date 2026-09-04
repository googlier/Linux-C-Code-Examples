#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    struct Singleton* next;
} Singleton;

Singleton* getInstance() {
    static Singleton* instances[MAX_OBJECTS] = {0};
    static int count = 0;

    if (count < MAX_OBJECTS) {
        instances[count] = (Singleton*)malloc(sizeof(Singleton));
        instances[count]->data = rand() % 100;
        instances[count]->next = NULL;
        count++;
    }

    return instances[0];
}

void freeInstances() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        free(instances[i]);
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance 1 Data: %d\n", instance1->data);
    printf("Instance 2 Data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    freeInstances();

    return 0;
}