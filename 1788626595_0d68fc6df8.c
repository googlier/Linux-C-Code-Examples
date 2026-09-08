#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 0;
    }
    instance->instance_count++;
    if (instance->instance_count > MAX_INSTANCES) {
        fprintf(stderr, "Cannot create more than one instance of Singleton\n");
        exit(1);
    }
    return instance;
}

void freeInstance() {
    free(getInstance());
}

// Problem: Generate a random number between 1 and 100 and display it

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    printf("Random number between 1 and 100: %d\n", random_number);
    freeInstance();
    return 0;
}