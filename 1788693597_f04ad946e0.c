#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define INSTANCE SingletonGetInstance()

typedef struct {
    int data;
    int (*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->add = &add;
    }
    return instance;
}

int add(int a, int b) {
    return a + b;
}

Singleton* SingletonGetInstance() {
    return getInstance();
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    INSTANCE->data = randomNumber;
    printf("Random Number: %d\n", INSTANCE->data);
    printf("Sum of Random Number and 50: %d\n", INSTANCE->add(INSTANCE->data, 50));
    return 0;
}