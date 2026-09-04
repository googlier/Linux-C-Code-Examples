#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
int* getInstance() {
    if (instance == 0) {
        instance = 1;
        return &instance;
    } else {
        return &instance;
    }
}

int main() {
    srand(time(0));  // Seed for random number generation
    int randomNumber = rand() % 100 + 1;  // Generate a random number between 1 and 100
    printf("Random Number: %d\n", randomNumber);

    int* instance = getInstance();
    if (*instance == 1) {
        printf("Singleton Pattern Instance Created\n");
    } else {
        printf("Singleton Pattern Instance Already Created\n");
    }

    return 0;
}