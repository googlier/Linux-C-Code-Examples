#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
} List;

List* create_list() {
    List *list = (List*)malloc(sizeof(List));
    list->nodes = NULL;
    list->size = 0;
    return list;
}

void add_node(List *list, int value) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->value = value;
    list->nodes = (Node*)realloc(list->nodes, (list->size + 1) * sizeof(Node));
    list->nodes[list->size] = *new_node;
    list->size++;
}

void print_list(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List *list = create_list();
    for (int i = 0; i < 10; i++) {
        add_node(list, rand() % 100);
    }
    print_list(list);
    free(list->nodes);
    free(list);
    return 0;
}