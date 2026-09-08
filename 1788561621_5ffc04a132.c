#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    int arr[size];
    int i;

    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    int max = arr[0];
    for (i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("The maximum number in the array is: %d\n", max);

    return 0;
}