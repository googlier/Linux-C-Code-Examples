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

// Problem: Generate a random number between 1 and 100 and return it
int generateRandomNumber() {
    return rand() % 100 + 1;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->data);
    freeInstance();
    return 0;
}