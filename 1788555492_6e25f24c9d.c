#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
static int *singleArray = NULL;

int* getSingletonArray() {
    if(singleArray == NULL) {
        singleArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for(int i = 0; i < ARRAY_SIZE; i++) {
            singleArray[i] = rand() % 100;
        }
    }
    return singleArray;
}

void freeSingletonArray() {
    if(singleArray != NULL) {
        free(singleArray);
        singleArray = NULL;
    }
}

int main() {
    srand(time(NULL));
    int *array = getSingletonArray();
    printf("Random Array: ");
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    freeSingletonArray();
    return 0;
}