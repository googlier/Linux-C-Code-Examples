#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;

    int array[n];
    for (int i = 0; i < n; i++) {
        array[i] = rand() % 100;
    }

    int min = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }

    printf("Minimum number: %d\n", min);

    return 0;
}