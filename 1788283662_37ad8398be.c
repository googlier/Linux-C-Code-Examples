#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void printArray(Node* array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i].value);
    }
    printf("\n");
}

void bubbleSort(Node* array, int size) {
    for(int i = 0; i < size-1; i++) {
        for(int j = 0; j < size-i-1; j++) {
            if(array[j].value > array[j+1].value) {
                Node temp = array[j];
                array[j] = array[j+1];
                array[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Node* array = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = *createNode(rand() % 1000);
    }
    printf("Original array:\n");
    printArray(array, ARRAY_SIZE);
    bubbleSort(array, ARRAY_SIZE);
    printf("Sorted array:\n");
    printArray(array, ARRAY_SIZE);
    free(array);
    return 0;
}