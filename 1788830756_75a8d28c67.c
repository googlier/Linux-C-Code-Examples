#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int min = array[0];
    for(int i = 1; i < ARRAY_SIZE; i++) {
        if(array[i] < min) {
            min = array[i];
        }
    }

    printf("Minimum element in array: %d\n", min);

    return 0;
}