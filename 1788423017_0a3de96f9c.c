#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES] = {0};
    if (instances[0].instance_count == 0) {
        instances[0].data = data;
        instances[0].instance_count++;
        return &instances[0];
    }
    return NULL;
}

void printData(Singleton* instance) {
    if (instance != NULL) {
        printf("Data: %d\n", instance->data);
    } else {
        printf("No instance available.\n");
    }
}

int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* instance = getInstance(data);
    printData(instance);

    return 0;
}