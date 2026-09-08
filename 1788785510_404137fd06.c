#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int count;
} Singleton;

static Singleton *instance[MAX_INSTANCE] = {NULL};

Singleton* getInstance() {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = 0;
        instance[0]->count = 1;
    } else {
        instance[0]->count++;
    }
    return instance[0];
}

void freeInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

void incrementData() {
    getInstance()->data++;
}

int getData() {
    return getInstance()->data;
}

int getInstanceCount() {
    return getInstance()->count;
}

void resetInstance() {
    freeInstance();
    getInstance();
}

int main() {
    srand(time(0));
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            incrementData();
        } else {
            printf("Current Data: %d, Instance Count: %d\n", getData(), getInstanceCount());
        }
    }

    resetInstance();
    printf("Instance Reset, New Instance Data: %d, Instance Count: %d\n", getData(), getInstanceCount());

    return 0;
}