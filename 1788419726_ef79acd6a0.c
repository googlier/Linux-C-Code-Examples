#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        count++;
    }

    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance
int main() {
    srand(time(0));

    int randomData = rand() % 100 + 1;

    Singleton* instance = getInstance(randomData);

    printf("Random data stored in singleton: %d\n", instance->data);

    return 0;
}