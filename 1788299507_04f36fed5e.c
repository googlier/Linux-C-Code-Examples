#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

typedef struct Node {
    Number data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void addNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

Number* getNthNode(LinkedList* list, int n) {
    Node* current = list->head;
    int count = 0;
    while (current != NULL) {
        if (count == n)
            return &current->data;
        count++;
        current = current->next;
    }
    return NULL;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        addNode(&list, rand() % 100);
    }

    printList(&list);

    int nth = rand() % 10;
    Number* nthNode = getNthNode(&list, nth);
    if (nthNode != NULL) {
        printf("Value at position %d: %d\n", nth, nthNode->value);
    } else {
        printf("Invalid position\n");
    }

    return 0;
}