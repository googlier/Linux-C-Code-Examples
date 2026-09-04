#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    int array[size];
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }

    printf("Sum: %d\n", sum);
    return 0;
}