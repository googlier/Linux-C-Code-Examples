#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* instance = NULL;
int created_instances = 0;

Singleton* getInstance(int data) {
    if (created_instances < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
        }
        created_instances++;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and print it using Singleton

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = getInstance(random_number);
    printf("Random number: %d\n", singleton->data);
    return 0;
}