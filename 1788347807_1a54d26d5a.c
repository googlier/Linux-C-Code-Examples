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
    static int created = 0;

    if(created < MAX_INSTANCES) {
        if(instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = rand() % 100;
            instance->instance_count = 1;
            created++;
        } else {
            instance->instance_count++;
        }
    }

    return instance;
}

void destroyInstance() {
    getInstance()->instance_count--;
    if(getInstance()->instance_count <= 0) {
        free(getInstance());
        getInstance() = NULL;
    }
}

// Problem: Generate a random number and store it in a singleton instance. Then, print the number 5 times.

int main() {
    srand(time(NULL));

    for(int i = 0; i < 5; i++) {
        getInstance()->data = rand() % 100;
        printf("Random number %d: %d\n", i+1, getInstance()->data);
    }

    for(int i = 0; i < 5; i++) {
        printf("Instance count %d: %d\n", i+1, getInstance()->instance_count);
        destroyInstance();
    }

    return 0;
}