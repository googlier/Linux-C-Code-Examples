#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Bag;

void initializeBag(Bag *bag) {
    bag->count = 0;
}

void addElement(Bag *bag, int element) {
    if (bag->count < SIZE) {
        bag->data[bag->count++] = element;
    } else {
        printf("Bag is full\n");
    }
}

int removeElement(Bag *bag) {
    if (bag->count > 0) {
        return bag->data[--bag->count];
    } else {
        printf("Bag is empty\n");
        return -1;
    }
}

void shuffleArray(int *array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Bag bag;
    initializeBag(&bag);

    int elements[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    shuffleArray(elements, SIZE);

    for (int i = 0; i < SIZE; i++) {
        addElement(&bag, elements[i]);
    }

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", removeElement(&bag));
    }

    return 0;
}