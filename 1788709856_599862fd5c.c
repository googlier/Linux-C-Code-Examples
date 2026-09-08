#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int arr[size];
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100 + 1;
    }
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    printf("The maximum number in the array is %d\n", max);
    return 0;
}