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

Singleton* getSingletonInstance(int data) {
    if (instance == NULL) {
        if (instance_count < MAX_INSTANCES) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance != NULL) {
                instance->data = data;
                instance_count++;
            }
        }
    }
    return instance;
}

// Problem: Generate and print a random number between 1 and 100

int main() {
    srand(time(0));
    int random_number = getSingletonInstance(rand() % 100 + 1)->data;
    printf("Random number: %d\n", random_number);
    return 0;
}