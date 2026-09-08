#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

// Problem: Generate a random number and store it in the singleton instance, then print it

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Random number stored in singleton: %d\n", singleton->data);
    return 0;
}