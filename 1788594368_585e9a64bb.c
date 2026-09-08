#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static int *instance = NULL;

// Singleton creation function
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    
    // Get Singleton instance
    int *num1 = getInstance();
    printf("Random number: %d\n", *num1);
    
    // Get another instance
    int *num2 = getInstance();
    printf("Same random number: %d\n", *num2);
    
    return 0;
}