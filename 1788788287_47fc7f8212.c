#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instances[MAX_INSTANCES] = { NULL };
    static int index = 0;

    if (index >= MAX_INSTANCES) {
        printf("Maximum instances reached!\n");
        return NULL;
    }

    if (instances[index] == NULL) {
        instances[index] = (Singleton*)malloc(sizeof(Singleton));
        instances[index]->data = data;
        instances[index]->instance = instances[index];
        index++;
    }

    return instances[0];
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    Singleton* singleton = getInstance(randomNumber);
    if (singleton != NULL) {
        printf("Random Number: %d\n", singleton->data);
    }
    return 0;
}