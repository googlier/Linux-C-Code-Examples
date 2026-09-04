#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance[MAX_INSTANCE] = { NULL };

Singleton* getInstance(int index) {
    if (index < MAX_INSTANCE && instance[index] == NULL) {
        instance[index] = (Singleton*)malloc(sizeof(Singleton));
        instance[index]->value = rand() % 100;
    }
    return instance[index];
}

// Problem: Implement a function that generates a random number and checks if it's even or odd
// Solution using Singleton Design Pattern to store the generated random number

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(0);
    int randomNum = singleton->value;

    if (randomNum % 2 == 0) {
        printf("Number %d is even\n", randomNum);
    } else {
        printf("Number %d is odd\n", randomNum);
    }

    return 0;
}