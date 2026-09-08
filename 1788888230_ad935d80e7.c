#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

void insertAtBeginning(LinkedList* list, Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

int removeAtBeginning(LinkedList* list) {
    if (list->size == 0) {
        return -1;
    }
    Node* temp = list->head;
    int value = temp->data.value;
    list->head = temp->next;
    free(temp);
    list->size--;
    return value;
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    Element elements[] = {{10}, {20}, {30}, {40}, {50}};
    for (int i = 0; i < 5; i++) {
        insertAtBeginning(&list, elements[i]);
    }

    while (list.size > 0) {
        printf("Removed: %d\n", removeAtBeginning(&list));
    }

    return 0;
}