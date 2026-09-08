#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arr[100];
    int i;

    for (i = 0; i < 100; i++) {
        arr[i] = rand() % 100;
    }

    int max = arr[0];
    for (i = 1; i < 100; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max value: %d\n", max);

    return 0;
}