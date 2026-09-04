#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} List;

List* create_list() {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node*)malloc(MAX * sizeof(Node));
    list->size = 0;
    return list;
}

void add_node(List* list, int value) {
    if (list->size < MAX) {
        list->nodes[list->size].data = value;
        list->size++;
    }
}

int get_node(List* list, int index) {
    if (index >= 0 && index < list->size) {
        return list->nodes[index].data;
    }
    return -1;
}

void free_list(List* list) {
    free(list->nodes);
    free(list);
}

void shuffle_list(List* list) {
    srand(time(NULL));
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = list->nodes[i];
        list->nodes[i] = list->nodes[j];
        list->nodes[j] = temp;
    }
}

int main() {
    List* list = create_list();
    for (int i = 0; i < 10; i++) {
        add_node(list, i);
    }
    shuffle_list(list);
    for (int i = 0; i < list->size; i++) {
        printf("%d ", get_node(list, i));
    }
    printf("\n");
    free_list(list);
    return 0;
}