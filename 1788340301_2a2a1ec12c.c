#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int key;
} Node;

typedef struct {
    Node *elements[MAX_SIZE];
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *arr) {
    arr->size = 0;
}

void insert(DynamicArray *arr, Node *node) {
    if (arr->size < MAX_SIZE) {
        arr->elements[arr->size++] = node;
    }
}

Node* search(DynamicArray *arr, int key) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->elements[i]->key == key) {
            return arr->elements[i];
        }
    }
    return NULL;
}

void delete(DynamicArray *arr, int key) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->elements[i]->key == key) {
            for (int j = i; j < arr->size - 1; j++) {
                arr->elements[j] = arr->elements[j + 1];
            }
            arr->size--;
            break;
        }
    }
}

void printArray(DynamicArray *arr) {
    printf("[");
    for (int i = 0; i < arr->size; i++) {
        printf("%d", arr->elements[i]->key);
        if (i < arr->size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initDynamicArray(&arr);

    for (int i = 0; i < 10; i++) {
        Node *node = (Node *)malloc(sizeof(Node));
        node->key = rand() % 100;
        insert(&arr, node);
    }

    printf("Original array: ");
    printArray(&arr);

    Node *foundNode = search(&arr, 50);
    if (foundNode != NULL) {
        printf("Found node with key 50\n");
    } else {
        printf("Node with key 50 not found\n");
    }

    delete(&arr, 50);

    printf("Array after deleting key 50: ");
    printArray(&arr);

    for (int i = 0; i < arr.size; i++) {
        free(arr.elements[i]);
    }

    return 0;
}