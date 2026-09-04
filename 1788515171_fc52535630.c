#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(0));
    int array[MAX], n = rand() % MAX + 1, i, j, key, pos;

    for (i = 0; i < n; i++) {
        array[i] = rand() % 1000;
    }

    printf("Original array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    key = rand() % 1000;
    pos = -1;

    for (i = 0; i < n; i++) {
        if (array[i] == key) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Key not found\n");
    } else {
        printf("Key found at position %d\n", pos);
    }

    return 0;
}