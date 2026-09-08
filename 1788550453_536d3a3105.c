#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int numbers[MAX], i, j, temp;

    // Generate random numbers
    for (i = 0; i < MAX; i++) {
        numbers[i] = rand() % 1000;
    }

    // Bubble sort
    for (i = 0; i < MAX - 1; i++) {
        for (j = 0; j < MAX - i - 1; j++) {
            if (numbers[j] > numbers[j + 1]) {
                temp = numbers[j];
                numbers[j] = numbers[j + 1];
                numbers[j + 1] = temp;
            }
        }
    }

    // Print sorted numbers
    for (i = 0; i < MAX; i++) {
        printf("%d ", numbers[i]);
    }

    return 0;
}