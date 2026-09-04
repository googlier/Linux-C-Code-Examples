#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

ListNode* createNode(int val) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

ListNode* reverseList(ListNode* head) {
    ListNode* prev = NULL;
    ListNode* current = head;
    ListNode* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    ListNode* head = NULL;
    for (int i = 0; i < n; i++) {
        if (head == NULL) {
            head = createNode(rand() % 100);
        } else {
            ListNode* temp = createNode(rand() % 100);
            temp->next = head;
            head = temp;
        }
    }
    printf("Original list: ");
    ListNode* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->val);
        temp = temp->next;
    }
    printf("\n");
    ListNode* reversedHead = reverseList(head);
    printf("Reversed list: ");
    temp = reversedHead;
    while (temp != NULL) {
        printf("%d ", temp->val);
        temp = temp->next;
    }
    printf("\n");
    while (head != NULL) {
        ListNode* next = head->next;
        free(head);
        head = next;
    }
    return 0;
}