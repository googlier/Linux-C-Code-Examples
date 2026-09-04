#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int count = 0;
    if (count < MAX_INSTANCE) {
        count++;
        instance[0].data = rand() % 100;
        return &instance[0];
    }
    return NULL;
}

void printData(Singleton* instance) {
    if (instance != NULL) {
        printf("Data: %d\n", instance->data);
    } else {
        printf("Instance not created\n");
    }
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printData(instance);
    return 0;
}