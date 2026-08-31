#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* createArray(int size, int (*factory)(void)) {
    void** array = (void**)malloc(size * sizeof(void*));
    for (int i = 0; i < size; i++) {
        array[i] = factory();
    }
    return array;
}

void destroyArray(void** array, int size, void (*destructor)(void*)) {
    for (int i = 0; i < size; i++) {
        destructor(array[i]);
    }
    free(array);
}

int main() {
    srand(time(NULL));
    
    int* randomNumbers = (int*)createArray(ARRAY_SIZE, (int (*)(void))rand);
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", randomNumbers[i]);
    }
    printf("\n");
    
    destroyArray((void**)randomNumbers, ARRAY_SIZE, (void (*)(void*))free);
    
    return 0;
}