#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static int* sharedData = NULL;

int* getSharedData() {
    if (sharedData == NULL) {
        sharedData = (int*)malloc(sizeof(int));
        *sharedData = rand() % 100;
    }
    return sharedData;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton shared data structure
int main() {
    srand(time(NULL));
    int* data = getSharedData();
    printf("Random Number: %d\n", *data);
    return 0;
}