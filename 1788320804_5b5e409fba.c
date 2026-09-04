#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    int value;
} Node;

typedef struct {
    Node *array;
    int size;
    int capacity;
} List;

List* create_list() {
    List *list = (List*)malloc(sizeof(List));
    list->array = (Node*)malloc(sizeof(Node) * 10);
    list->size = 0;
    list->capacity = 10;
    return list;
}

void destroy_list(List *list) {
    free(list->array);
    free(list);
}

void add_node(List *list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->array = (Node*)realloc(list->array, sizeof(Node) * list->capacity);
    }
    list->array[list->size].value = value;
    list->size++;
}

void print_list(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->array[i].value);
    }
    printf("\n");
}

int main() {
    List *list = create_list();
    add_node(list, 10);
    add_node(list, 20);
    add_node(list, 30);
    print_list(list);
    destroy_list(list);
    return 0;
}