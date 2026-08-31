```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* instance = NULL;
int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number between 1 and 100 and display it

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    freeInstance();
    return 0;
}
```