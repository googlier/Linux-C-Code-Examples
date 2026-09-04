#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    return newNode;
}

void printArray(Node* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");
}

void shuffleArray(Node* arr, int size) {
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    Node arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = *createNode(i + 1);
    }
    shuffleArray(arr, ARRAY_SIZE);
    printArray(arr, ARRAY_SIZE);
    return 0;
}