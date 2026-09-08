#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* get_instance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance != NULL) {
                instance->data = rand() % 100;
                instance_count++;
            }
        }
    }
    return instance;
}

void free_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate and print 10 random numbers between 1 and 100 using a Singleton pattern to ensure only one instance exists

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Singleton* singleton = get_instance();
        if (singleton != NULL) {
            printf("Random Number %d: %d\n", i+1, singleton->data);
        }
    }
    free_instance();
    return 0;
}