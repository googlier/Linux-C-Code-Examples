#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static int* instance = NULL;

// Function to get the singleton instance
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Function to free the singleton instance
void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Main function
int main() {
    srand(time(NULL));
    int* num1 = getInstance();
    printf("Number 1: %d\n", *num1);
    freeInstance();
    int* num2 = getInstance();
    printf("Number 2: %d\n", *num2);
    return 0;
}