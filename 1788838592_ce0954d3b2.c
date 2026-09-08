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

List* createList(int size) {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
    return list;
}

void addNode(List* list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].value == 0) {
            list->nodes[i].value = value;
            return;
        }
    }
}

void displayList(List* list) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].value != 0) {
            printf("%d ", list->nodes[i].value);
        }
    }
    printf("\n");
}

void shuffleList(List* list) {
    srand(time(NULL));
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = list->nodes[i];
        list->nodes[i] = list->nodes[j];
        list->nodes[j] = temp;
    }
}

int main() {
    List* myList = createList(10);
    for (int i = 1; i <= 10; i++) {
        addNode(myList, i);
    }
    shuffleList(myList);
    displayList(myList);
    free(myList->nodes);
    free(myList);
    return 0;
}