#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;

    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    int max = arr[0];
    for(int i = 1; i < size; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max element: %d\n", max);

    return 0;
}