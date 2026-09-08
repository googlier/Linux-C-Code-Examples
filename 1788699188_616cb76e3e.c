#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
} List;

List* createList() {
    List *list = (List*)malloc(sizeof(List));
    list->head = NULL;
    return list;
}

void addNode(List *list, int val) {
    ListNode *newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->val = val;
    newNode->next = list->head;
    list->head = newNode;
}

ListNode* reverseList(ListNode *head) {
    ListNode *prev = NULL, *next = NULL;
    while (head != NULL) {
        next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

void printList(ListNode *head) {
    while (head != NULL) {
        printf("%d -> ", head->val);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    List *list = createList();
    for (int i = 0; i < 10; i++) {
        addNode(list, rand() % 100);
    }
    printf("Original list: ");
    printList(list->head);
    list->head = reverseList(list->head);
    printf("Reversed list: ");
    printList(list->head);
    return 0;
}