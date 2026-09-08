#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} List;

List* create_list(int capacity) {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node*)malloc(capacity * sizeof(Node));
    list->size = 0;
    list->capacity = capacity;
    return list;
}

void add_node(List* list, int value) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

void destroy_list(List* list) {
    free(list->nodes);
    free(list);
}

void sort_list(List* list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->nodes[j].value > list->nodes[j + 1].value) {
                Node temp = list->nodes[j];
                list->nodes[j] = list->nodes[j + 1];
                list->nodes[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    List* list = create_list(10);
    for (int i = 0; i < 10; i++) {
        add_node(list, rand() % 100);
    }
    sort_list(list);
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
    destroy_list(list);
    return 0;
}