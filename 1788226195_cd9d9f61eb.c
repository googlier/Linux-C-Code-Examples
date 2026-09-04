#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arraySize = rand() % 10 + 1;
    int* array = (int*)malloc(arraySize * sizeof(int));
    
    for(int i = 0; i < arraySize; i++) {
        array[i] = rand() % 100;
    }
    
    int max = array[0];
    for(int i = 1; i < arraySize; i++) {
        if(array[i] > max) {
            max = array[i];
        }
    }
    
    printf("Maximum element in the array: %d\n", max);
    
    free(array);
    return 0;
}