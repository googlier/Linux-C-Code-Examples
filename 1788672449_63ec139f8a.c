#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(NULL));
    struct Singleton* mySingleton = getInstance();
    printf("Random value in Singleton: %d\n", mySingleton->value);
    return 0;
}