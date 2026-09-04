#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
} LinkedList;

void insertNode(LinkedList *list, int value) {
    ListNode *newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->val = value;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList *list) {
    ListNode *current = list->head;
    while (current != NULL) {
        printf("%d ", current->val);
        current = current->next;
    }
    printf("\n");
}

void reverseList(LinkedList *list) {
    ListNode *prev = NULL;
    ListNode *current = list->head;
    ListNode *next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

int main() {
    LinkedList list;
    list.head = NULL;
    srand(time(0));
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