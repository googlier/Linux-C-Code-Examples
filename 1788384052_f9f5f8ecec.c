#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance pointer
static int* instance = NULL;

// Singleton function
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Main function
int main() {
    srand(time(0));
    int* value = getInstance();
    printf("Singleton Value: %d\n", *value);
    return 0;
}