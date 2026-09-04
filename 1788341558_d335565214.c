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
    int target = rand() % 100;
    int found = 0;
    for (int i = 0; i < size; i++) {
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