#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Function to demonstrate the problem: Generate a random number between 1 and 100
int generateRandomNumber() {
    return rand() % 100 + 1;
}

int main() {
    srand(time(NULL));
    
    // Get the Singleton instance
    struct Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Generate and print a random number
    int randomNumber = generateRandomNumber();
    printf("Random number: %d\n", randomNumber);

    return 0;
}