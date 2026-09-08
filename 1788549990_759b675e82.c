#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton *instance = NULL;
int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
            instance_count++;
        }
    } else {
        printf("Cannot create more than %d instances\n", MAX_INSTANCES);
    }
    return instance;
}

// Problem: Generate a random number and ensure only one instance of its value exists throughout the program

int main() {
    srand(time(0));

    int random_number = rand() % 100;
    Singleton* singleton = getInstance(random_number);

    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    } else {
        printf("Failed to get singleton instance\n");
    }

    return 0;
}