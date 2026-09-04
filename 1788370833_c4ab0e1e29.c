#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

int main() {
    srand(time(0));
    int size = rand() % (MAX - 2) + 3;
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max element: %d\n", max);

    return 0;
}