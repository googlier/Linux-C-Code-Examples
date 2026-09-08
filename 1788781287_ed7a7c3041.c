#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance();

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        if (MAX_INSTANCES == 1) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = 0;
            instance->count = 0;
        } else {
            printf("Cannot create more than one instance\n");
            exit(1);
        }
    }
    return instance;
}

// Problem: Generate a random number and count its occurrences

int main() {
    srand(time(NULL));
    int target = rand() % 100;
    int count = 0;
    Singleton* singleton = getInstance();

    for (int i = 0; i < 100; i++) {
        int num = rand() % 100;
        if (num == target) {
            count++;
        }
    }

    singleton->data = target;
    singleton->count = count;

    printf("Target: %d\n", singleton->data);
    printf("Occurrences: %d\n", singleton->count);

    free(instance);
    return 0;
}