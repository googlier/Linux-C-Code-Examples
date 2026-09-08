#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function to generate a random number and store it in a singleton instance

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Random number in Singleton: %d\n", singleton->data);
    freeInstance();
    return 0;
}