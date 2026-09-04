#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    int max = array[0];
    for (int i = 1; i < SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("The maximum number is: %d\n", max);

    return 0;
}