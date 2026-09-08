#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    if (instance[0].instanceCount == 0) {
        instance[0].data = rand() % 100;
        instance[0].instanceCount++;
    }
    return instance;
}

void printData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}