#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
static int* instance = NULL;
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(SIZE * sizeof(int));
        srand(time(0));
        for (int i = 0; i < SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Problem: Generate and print an array of 10 random integers between 0 and 99

int main() {
    int* randomArray = getInstance();
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", randomArray[i]);
    }
    printf("\n");
    free(instance);
    return 0;
}