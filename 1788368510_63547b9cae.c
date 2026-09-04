#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int arr[SIZE];
    int target = rand() % 100;
    int found = 0;

    // Generate random numbers
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Linear search pattern
    for (int i = 0; i < SIZE; i++) {
        if (arr[i] == target) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Target %d found\n", target);
    } else {
        printf("Target %d not found\n", target);
    }

    return 0;
}