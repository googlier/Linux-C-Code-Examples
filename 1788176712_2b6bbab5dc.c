#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }
    return instance;
}

void displayData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    displayData();
    return 0;
}