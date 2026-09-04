#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    static int created = 0;

    if (created < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        created++;
    }
    return instance;
}

void displayData(Singleton *instance) {
    if (instance != NULL) {
        printf("Data: %d\n", instance->data);
    } else {
        printf("Instance not created.\n");
    }
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;

    Singleton *singletonInstance = getInstance(randomValue);
    displayData(singletonInstance);

    return 0;
}