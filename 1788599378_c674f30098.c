#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arr[100];
    int n = rand() % 50 + 1;
    int i;

    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    int smallest = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] < smallest) {
            smallest = arr[i];
        }
    }

    printf("Smallest number in the array: %d\n", smallest);

    return 0;
}