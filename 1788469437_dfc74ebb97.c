#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(0));
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    int min = arr[0];
    int max = arr[0];
    for (int i = 1; i < MAX; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Min: %d\n", min);
    printf("Max: %d\n", max);

    return 0;
}