#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int target = rand() % 100;
    int found = 0;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        if (array[i] == target) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Target %d found in array\n", target);
    } else {
        printf("Target %d not found in array\n", target);
    }

    return 0;
}