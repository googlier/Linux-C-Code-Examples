#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} LinkedList;

LinkedList *create_list() {
    LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
    list->nodes = (Node *)malloc(sizeof(Node) * ARRAY_SIZE);
    list->size = 0;
    list->capacity = ARRAY_SIZE;
    return list;
}

void insert(LinkedList *list, int value) {
    if (list->size >= list->capacity) {
        printf("List is full\n");
        return;
    }
    list->nodes[list->size].data = value;
    list->size++;
}

void print_list(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList *list = create_list();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(list, rand() % 100);
    }

    print_list(list);

    free(list->nodes);
    free(list);

    return 0;
}