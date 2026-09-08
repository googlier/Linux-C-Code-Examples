#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} List;

List* createList(int size) {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
    return list;
}

void addNode(List* list, int value) {
    if (list->size > 0) {
        list->nodes[list->size - 1].value = value;
        list->size--;
    }
}

void printList(List* list) {
    printf("List: ");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX + 1;
    List* list = createList(size);

    for (int i = 0; i < size; i++) {
        addNode(list, rand() % 100);
    }

    printList(list);

    free(list->nodes);
    free(list);

    return 0;
}