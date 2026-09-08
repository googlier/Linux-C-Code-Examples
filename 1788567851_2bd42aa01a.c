#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static struct Singleton {
    int data;
} *instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = data;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    struct Singleton* mySingleton = getInstance(randomData);
    printf("Singleton Data: %d\n", mySingleton->data);

    // Simulate some operations
    mySingleton->data += 10;
    printf("Modified Singleton Data: %d\n", mySingleton->data);

    destroyInstance();
    return 0;
}