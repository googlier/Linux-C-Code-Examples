#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(0));

    // Generate a random number
    int randomNumber = rand() % 100;

    // Store the random number in Singleton instance
    getInstance()->data = randomNumber;

    // Print the stored number
    printf("Random Number: %d\n", getInstance()->data);

    return 0;
}