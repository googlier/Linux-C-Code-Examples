#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} List;

List *create_list(int size) {
    List *list = (List *)malloc(sizeof(List));
    list->nodes = (Node *)malloc(size * sizeof(Node));
    list->size = size;
    return list;
}

void add_node(List *list, int value) {
    if (list->size > 0) {
        list->nodes[0].data = value;
        list->size--;
    }
}

int get_node(List *list, int index) {
    if (index >= 0 && index < list->size) {
        return list->nodes[index].data;
    }
    return -1;
}

void destroy_list(List *list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    List *list = create_list(ARRAY_SIZE);
    add_node(list, random_value);
    printf("Random value added to list: %d\n", get_node(list, 0));
    destroy_list(list);
    return 0;
}