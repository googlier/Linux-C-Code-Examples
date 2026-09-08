#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

Data removeFirst(LinkedList* list) {
    if (list->head == NULL) {
        Data zero = {0};
        return zero;
    }
    Node* temp = list->head;
    Data data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list = {NULL};
    Data data1 = {10};
    Data data2 = {20};
    insert(&list, data1);
    insert(&list, data2);
    printList(&list);
    Data removedData = removeFirst(&list);
    printf("Removed: %d\n", removedData.value);
    printList(&list);
    return 0;
}