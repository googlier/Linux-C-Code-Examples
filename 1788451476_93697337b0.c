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
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->count = 0;
        instanceCount++;
    }
    return instance;
}

void updateData(int newData) {
    Singleton* instance = getInstance();
    instance->data = newData;
    instance->count++;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

int getCount() {
    Singleton* instance = getInstance();
    return instance->count;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        updateData(rand() % 100);
        printf("Data: %d, Count: %d\n", getData(), getCount());
    }

    return 0;
}