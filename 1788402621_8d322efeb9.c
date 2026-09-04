#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

ListNode* createNode(int val) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    node->val = val;
    node->next = NULL;
    return node;
}

void insertNode(ListNode** head, int val) {
    ListNode* newNode = createNode(val);
    if (*head == NULL) {
        *head = newNode;
    } else {
        ListNode* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

int searchNode(ListNode* head, int target) {
    ListNode* temp = head;
    int index = 0;
    while (temp != NULL) {
        if (temp->val == target) {
            return index;
        }
        temp = temp->next;
        index++;
    }
    return -1;
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    ListNode* head = NULL;
    for (int i = 0; i < n; i++) {
        insertNode(&head, rand() % 100);
    }
    int target = rand() % 100;
    int result = searchNode(head, target);
    printf("Linked list contains %d nodes\n", n);
    printf("Target %d found at index %d\n", target, result);
    return 0;
}