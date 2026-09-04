#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Box;

void* (*strategy)(Box*, int);

Box* create_box(int value) {
    Box* box = (Box*)malloc(sizeof(Box));
    box->value = value;
    return box;
}

void destroy_box(Box* box) {
    free(box);
}

Box* max_box(Box* boxes, int count) {
    Box* max = boxes;
    for (int i = 1; i < count; i++) {
        if (boxes[i].value > max->value) {
            max = &boxes[i];
        }
    }
    return max;
}

Box* min_box(Box* boxes, int count) {
    Box* min = boxes;
    for (int i = 1; i < count; i++) {
        if (boxes[i].value < min->value) {
            min = &boxes[i];
        }
    }
    return min;
}

Box* apply_strategy(Box* boxes, int count) {
    return strategy(boxes, count);
}

int main() {
    srand(time(0));
    Box* boxes = (Box*)malloc(SIZE * sizeof(Box));
    for (int i = 0; i < SIZE; i++) {
        boxes[i] = *create_box(rand() % 100);
    }

    printf("Original boxes:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", boxes[i].value);
    }
    printf("\n");

    strategy = max_box;
    Box* result = apply_strategy(boxes, SIZE);
    printf("Max box: %d\n", result->value);

    strategy = min_box;
    result = apply_strategy(boxes, SIZE);
    printf("Min box: %d\n", result->value);

    for (int i = 0; i < SIZE; i++) {
        destroy_box(&boxes[i]);
    }
    free(boxes);

    return 0;
}