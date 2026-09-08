#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % MAX_NUM;
}

int main() {
    srand(time(NULL));

    int array[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        array[i] = generate_random_number();
    }

    int target = generate_random_number();
    int found = 0;

    for (int i = 0; i < MAX_NUM; i++) {
        if (array[i] == target) {
            printf("Target %d found at index %d\n", target, i);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Target %d not found in the array\n", target);
    }

    return 0;
}