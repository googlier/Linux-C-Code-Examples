#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static int* instance = NULL;

// Function to create an instance
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Function to get the value from the instance
int getInstanceValue() {
    return *getInstance();
}

int main() {
    srand(time(NULL));
    printf("Random number: %d\n", getInstanceValue());
    return 0;
}