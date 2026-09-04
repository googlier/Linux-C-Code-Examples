#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int data;
    struct Singleton *instances[MAX_OBJECTS];
} Singleton;

Singleton* getInstance(int data) {
    static int count = 0;
    if (count < MAX_OBJECTS) {
        Singleton *inst = malloc(sizeof(Singleton));
        inst->data = data;
        for (int i = 0; i < count; i++) {
            inst->instances[i] = NULL;
        }
        inst->instances[count] = inst;
        count++;
        return inst;
    }
    return NULL;
}

void printInstances() {
    static int count = 0;
    if (count < MAX_OBJECTS) {
        for (int i = 0; i <= count; i++) {
            if (i == count) {
                printf("Instance %d: %d\n", i, getInstance(i)->data);
            } else if (getInstance(i) != NULL) {
                printf("Instance %d: %d\n", i, getInstance(i)->data);
            }
        }
        count++;
    }
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton *inst = getInstance(randomData);
    if (inst != NULL) {
        printf("Data: %d\n", inst->data);
    } else {
        printf("Instance limit reached.\n");
    }

    printInstances();

    return 0;
}