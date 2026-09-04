#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static_instance

struct Singleton {
    int data;
    struct Singleton *instance;
};

static struct Singleton *SINGLETON_INSTANCE = NULL;

struct Singleton* getInstance() {
    if (SINGLETON_INSTANCE == NULL) {
        SINGLETON_INSTANCE = (struct Singleton*)malloc(sizeof(struct Singleton));
        SINGLETON_INSTANCE->instance = SINGLETON_INSTANCE;
        srand(time(NULL));
        SINGLETON_INSTANCE->data = rand() % 100;
    }
    return SINGLETON_INSTANCE;
}

// Problem: Generate a random number between 1 and 100 and ensure it's unique across multiple runs of the program

int main() {
    struct Singleton *singleton = getInstance();
    printf("Random Unique Number: %d\n", singleton->data);
    return 0;
}