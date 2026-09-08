#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int array[SIZE];
    int *ptr = array;

    for(int i = 0; i < SIZE; i++) {
        *(ptr + i) = rand() % 100;
    }

    int max = *ptr;
    for(int i = 1; i < SIZE; i++) {
        if(*(ptr + i) > max) {
            max = *(ptr + i);
        }
    }

    printf("The maximum element is: %d\n", max);

    return 0;
}