#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Item;

Item* findMax(Item* array, int size) {
    Item* max = array;
    for (int i = 1; i < size; i++) {
        if (array[i].value > max->value) {
            max = &array[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Item array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i].value = rand() % 100;
    }

    Item* maxItem = findMax(array, ARRAY_SIZE);
    printf("Max value: %d\n", maxItem->value);

    return 0;
}