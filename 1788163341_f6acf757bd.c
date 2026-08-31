#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node **nodes;
    int count;
} List;

List* create_list() {
    List *list = (List *)malloc(sizeof(List));
    list->nodes = (Node **)malloc(10 * sizeof(Node *));
    list->count = 0;
    return list;
}

void add_node(List *list, Node *node) {
    list->nodes[list->count++] = node;
}

void shuffle_list(List *list) {
    srand(time(NULL));
    for (int i = list->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node *temp = list->nodes[i];
        list->nodes[i] = list->nodes[j];
        list->nodes[j] = temp;
    }
}

void print_list(List *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i]->value);
    }
    printf("\n");
}

int main() {
    List *list = create_list();
    for (int i = 0; i < 10; i++) {
        Node *node = (Node *)malloc(sizeof(Node));
        node->value = i;
        add_node(list, node);
    }

    shuffle_list(list);
    print_list(list);

    for (int i = 0; i < list->count; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);

    return 0;
}