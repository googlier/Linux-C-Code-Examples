#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} List;

List* create_list() {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node**)malloc(SIZE * sizeof(Node*));
    list->size = 0;
    list->capacity = SIZE;
    return list;
}

void add(List* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node**)realloc(list->nodes, list->capacity * sizeof(Node*));
    }
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    list->nodes[list->size++] = node;
}

void sort_list(List* list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->nodes[j]->data > list->nodes[j + 1]->data) {
                Node* temp = list->nodes[j];
                list->nodes[j] = list->nodes[j + 1];
                list->nodes[j + 1] = temp;
            }
        }
    }
}

void print_list(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List* list = create_list();
    for (int i = 0; i < SIZE; i++) {
        add(list, rand() % 1000);
    }
    sort_list(list);
    print_list(list);
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
    return 0;
}