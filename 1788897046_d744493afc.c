#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int arr[MAX];
    int size = rand() % MAX + 1;

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }

    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max value: %d\n", max);

    return 0;
}