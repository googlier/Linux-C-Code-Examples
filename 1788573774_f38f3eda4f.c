#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

LinkedList* createLinkedList(int size) {
    LinkedList* list = malloc(sizeof(LinkedList));
    list->nodes = malloc(size * sizeof(Node));
    list->size = size;
    return list;
}

void insert(LinkedList* list, int value, int index) {
    for (int i = list->size - 1; i > index; i--) {
        list->nodes[i] = list->nodes[i - 1];
    }
    list->nodes[index].value = value;
}

int removeNode(LinkedList* list, int index) {
    int value = list->nodes[index].value;
    for (int i = index; i < list->size - 1; i++) {
        list->nodes[i] = list->nodes[i + 1];
    }
    list->size--;
    return value;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 10;
    LinkedList* list = createLinkedList(size);
    for (int i = 0; i < size; i++) {
        list->nodes[i].value = rand() % 100;
    }
    printf("Original List: ");
    printList(list);

    int index = rand() % size;
    int value = rand() % 100;
    insert(list, value, index);
    printf("List after inserting %d at index %d: ", value, index);
    printList(list);

    index = rand() % (list->size + 1);
    value = removeNode(list, index);
    printf("List after removing node at index %d: ", index);
    printList(list);

    free(list->nodes);
    free(list);

    return 0;
}