#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->nodes = (Node**)malloc(10 * sizeof(Node*));
    arr->size = 0;
    arr->capacity = 10;
    return arr;
}

void add_node(Array* arr, Node* node) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->nodes = (Node**)realloc(arr->nodes, arr->capacity * sizeof(Node*));
    }
    arr->nodes[arr->size++] = node;
}

Node* create_node(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->nodes[i]->value);
    }
    printf("\n");
}

void destroy_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        free(arr->nodes[i]);
    }
    free(arr->nodes);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array* arr = create_array();
    for (int i = 0; i < 20; i++) {
        Node* node = create_node(rand() % 100);
        add_node(arr, node);
    }
    print_array(arr);
    destroy_array(arr);
    return 0;
}