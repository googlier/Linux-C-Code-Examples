#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Bag;

void initBag(Bag *bag) {
    bag->count = 0;
}

int isEmpty(Bag *bag) {
    return bag->count == 0;
}

int isFull(Bag *bag) {
    return bag->count == SIZE;
}

void addElement(Bag *bag, int element) {
    if (!isFull(bag)) {
        bag->data[bag->count++] = element;
    }
}

int removeElement(Bag *bag) {
    if (!isEmpty(bag)) {
        return bag->data[--bag->count];
    }
    return -1;
}

void shuffleArray(int array[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Bag bag;
    initBag(&bag);
    int array[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    shuffleArray(array, SIZE);

    for (int i = 0; i < SIZE; i++) {
        addElement(&bag, array[i]);
    }

    while (!isEmpty(&bag)) {
        printf("%d ", removeElement(&bag));
    }

    return 0;
}