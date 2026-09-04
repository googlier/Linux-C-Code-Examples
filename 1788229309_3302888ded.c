#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Box;

typedef struct {
    Box* boxes;
    int count;
} Bag;

void initializeBag(Bag* bag) {
    bag->boxes = (Box*)malloc(ARRAY_SIZE * sizeof(Box));
    bag->count = ARRAY_SIZE;
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        bag->boxes[i].value = rand() % 100;
    }
}

void printBag(const Bag* bag) {
    for (int i = 0; i < bag->count; i++) {
        printf("%d ", bag->boxes[i].value);
    }
    printf("\n");
}

void swap(Box* a, Box* b) {
    Box temp = *a;
    *a = *b;
    *b = temp;
}

void sortBag(Bag* bag) {
    for (int i = 0; i < bag->count - 1; i++) {
        for (int j = 0; j < bag->count - i - 1; j++) {
            if (bag->boxes[j].value > bag->boxes[j + 1].value) {
                swap(&bag->boxes[j], &bag->boxes[j + 1]);
            }
        }
    }
}

int main() {
    Bag myBag;
    initializeBag(&myBag);
    printf("Original Bag: ");
    printBag(&myBag);
    sortBag(&myBag);
    printf("Sorted Bag: ");
    printBag(&myBag);
    free(myBag.boxes);
    return 0;
}