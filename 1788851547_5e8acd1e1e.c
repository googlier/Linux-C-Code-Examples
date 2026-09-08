#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} List;

void initList(List* list, int size) {
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
    for (int i = 0; i < size; i++) {
        list->nodes[i].data = rand() % 100;
    }
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void reverseList(List* list) {
    for (int i = 0; i < list->size / 2; i++) {
        Node temp = list->nodes[i];
        list->nodes[i] = list->nodes[list->size - i - 1];
        list->nodes[list->size - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list, 10);
    printf("Original list: ");
    printList(&list);
    reverseList(&list);
    printf("Reversed list: ");
    printList(&list);
    free(list.nodes);
    return 0;
}