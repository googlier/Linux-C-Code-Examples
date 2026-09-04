#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int array[size];

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    int smallest = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < smallest) {
            smallest = array[i];
        }
    }

    printf("Smallest number: %d\n", smallest);
    return 0;
}