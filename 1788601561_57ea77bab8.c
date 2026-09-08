#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int findMiddle(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->value;
}

int main() {
    LinkedList list;
    initList(&list);
    insertNode(&list, 3);
    insertNode(&list, 2);
    insertNode(&list, 1);
    printf("Middle element: %d\n", findMiddle(&list));
    return 0;
}