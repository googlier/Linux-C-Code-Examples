#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function that generates a random number between a given range and updates it in the Singleton instance

void updateRandomNumber(int min, int max) {
    struct Singleton* singleton = getInstance();
    singleton->data = (rand() % (max - min + 1)) + min;
}

int getRandomNumber() {
    struct Singleton* singleton = getInstance();
    return singleton->data;
}

int main() {
    srand(time(NULL));
    updateRandomNumber(1, 100);
    printf("Random Number: %d\n", getRandomNumber());
    destroyInstance();
    return 0;
}