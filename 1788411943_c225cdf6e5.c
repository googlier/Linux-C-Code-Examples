#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Declare a global variable of type int
static int *instance = NULL;

// Function to get the instance of the singleton
int* getInstance() {
    if (instance == NULL) {
        instance = (int*) malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Function to increment the value of the singleton instance
void increment() {
    (*getInstance())++;
}

// Function to decrement the value of the singleton instance
void decrement() {
    if (*getInstance() > 0) {
        (*getInstance())--;
    }
}

// Function to get the value of the singleton instance
int getValue() {
    return *getInstance();
}

int main() {
    srand(time(0));

    increment();
    increment();
    increment();
    increment();
    decrement();
    decrement();
    printf("Value: %d\n", getValue());

    return 0;
}