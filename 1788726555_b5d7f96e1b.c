#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = -1;
int* getInstance() {
    if (instance == -1) {
        instance = (int*)malloc(sizeof(int));
        *instance = 42;  // Random value
    }
    return &instance;
}

int main() {
    srand(time(0));
    int* singleton = getInstance();
    printf("Singleton Value: %d\n", *singleton);
    free(singleton);  // Free memory
    return 0;
}