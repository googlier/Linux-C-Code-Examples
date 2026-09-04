#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int count;
} List;

void init_list(List* list) {
    list->nodes = (Node*)malloc(SIZE * sizeof(Node));
    list->count = 0;
}

void add_node(List* list, int value) {
    if (list->count < SIZE) {
        list->nodes[list->count].value = value;
        list->count++;
    }
}

void print_list(List* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void destroy_list(List* list) {
    free(list->nodes);
    list->nodes = NULL;
    list->count = 0;
}

int main() {
    srand(time(NULL));
    List list;
    init_list(&list);

    for (int i = 0; i < 5; i++) {
        add_node(&list, rand() % 100);
    }

    print_list(&list);

    destroy_list(&list);

    return 0;
}