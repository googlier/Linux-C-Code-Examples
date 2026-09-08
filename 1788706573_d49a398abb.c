#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
    int index;
} Element;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

void shuffle(Element *array, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&array[i], &array[j]);
    }
}

int partition(Element *array, int low, int high) {
    int pivot = array[high].value;
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (array[j].value < pivot) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return i + 1;
}

void quicksort(Element *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quicksort(array, low, pi - 1);
        quicksort(array, pi + 1, high);
    }
}

int main() {
    Element array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i].value = rand() % 100;
        array[i].index = i;
    }

    shuffle(array, ARRAY_SIZE);
    quicksort(array, 0, ARRAY_SIZE - 1);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i].value);
    }

    return 0;
}