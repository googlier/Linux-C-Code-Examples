#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
} List;

List* create_list() {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node**)malloc(MAX * sizeof(Node*));
    list->size = 0;
    return list;
}

void add_node(List* list, Node* node) {
    if (list->size < MAX) {
        list->nodes[list->size++] = node;
    }
}

Node* create_node(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void print_list(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i]->value);
    }
    printf("\n");
}

int main() {
    List* list = create_list();
    for (int i = 0; i < 10; i++) {
        Node* node = create_node(rand() % 100);
        add_node(list, node);
    }
    print_list(list);
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
    return 0;
}