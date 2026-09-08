#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

int main() {
    int* myArray = getInstance();
    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", myArray[i]);
    }
    printf("\n");
    free(myArray);
    return 0;
}