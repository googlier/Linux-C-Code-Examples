#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int data;
    struct ListNode* next;
} ListNode;

typedef struct LinkedList {
    ListNode* head;
} LinkedList;

void insertNode(LinkedList* list, int data) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int searchNode(LinkedList* list, int key) {
    ListNode* current = list->head;
    while (current != NULL) {
        if (current->data == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }

    int key = rand() % 100;
    int result = searchNode(&list, key);

    if (result == 1) {
        printf("Key %d found in the list\n", key);
    } else {
        printf("Key %d not found in the list\n", key);
    }

    return 0;
}