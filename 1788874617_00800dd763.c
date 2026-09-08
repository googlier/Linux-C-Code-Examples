#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int array[MAX], n, i, j, key;
    n = rand() % MAX + 1;
    for(i = 0; i < n; i++) {
        array[i] = rand() % 100;
    }

    for(i = 1; i < n; i++) {
        key = array[i];
        j = i - 1;
        while(j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }
        array[j + 1] = key;
    }

    printf("Sorted array: \n");
    for(i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    return 0;
}