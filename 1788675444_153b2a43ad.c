#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int data;
    struct ListNode* next;
} ListNode;

typedef struct List {
    ListNode* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void insertNode(List* list, int data) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(List* list) {
    ListNode* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void reverseList(List* list) {
    ListNode* prev = NULL;
    ListNode* current = list->head;
    ListNode* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

int main() {
    srand(time(0));
    List list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }
    printf("Original List: ");
    printList(&list);
    reverseList(&list);
    printf("Reversed List: ");
    printList(&list);
    return 0;
}