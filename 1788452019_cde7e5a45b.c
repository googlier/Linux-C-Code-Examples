#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box** boxes;
    int size;
} Bag;

Bag* createBag(int size) {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->boxes = (Box**)malloc(size * sizeof(Box*));
    for (int i = 0; i < size; i++) {
        bag->boxes[i] = (Box*)malloc(sizeof(Box));
        bag->boxes[i]->value = rand() % 100;
    }
    bag->size = size;
    return bag;
}

void shuffleBag(Bag* bag) {
    for (int i = bag->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Box* temp = bag->boxes[i];
        bag->boxes[i] = bag->boxes[j];
        bag->boxes[j] = temp;
    }
}

void printBag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->boxes[i]->value);
    }
    printf("\n");
}

void freeBag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        free(bag->boxes[i]);
    }
    free(bag->boxes);
    free(bag);
}

int main() {
    srand(time(0));
    Bag* bag = createBag(10);
    printf("Original Bag: ");
    printBag(bag);
    shuffleBag(bag);
    printf("Shuffled Bag: ");
    printBag(bag);
    freeBag(bag);
    return 0;
}