#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} List;

void initList(List* list, int size) {
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
}

void addNode(List* list, int index, int value) {
    if (index >= 0 && index <= list->size) {
        for (int i = list->size; i > index; i--) {
            list->nodes[i] = list->nodes[i - 1];
        }
        list->nodes[index].value = value;
        list->size++;
    }
}

void displayList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List myList;
    initList(&myList, 0);

    for (int i = 0; i < 10; i++) {
        int index = rand() % (i + 1);
        addNode(&myList, index, rand() % 100);
    }

    displayList(&myList);

    free(myList.nodes);

    return 0;
}