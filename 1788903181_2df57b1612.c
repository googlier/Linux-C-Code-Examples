#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance != NULL) {
                instance->data = data;
                instance_count++;
            }
        } else {
            instance->data = data;
        }
    }
    return instance;
}

// Problem: Generate a random integer between 1 and 100 and print it using the Singleton pattern

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = getInstance(random_number);
    printf("Random number: %d\n", singleton->data);
    return 0;
}