#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
    struct ListNode* next;
} ListNode;

ListNode* createNode(int value) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->number = value;
    newNode->next = NULL;
    return newNode;
}

void addNode(ListNode** head, int value) {
    ListNode* newNode = createNode(value);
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

void printList(ListNode* head) {
    ListNode* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->number);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(ListNode* head) {
    ListNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    srand(time(NULL));

    ListNode* head = NULL;

    for (int i = 0; i < 10; i++) {
        addNode(&head, rand() % 100);
    }

    printf("Original List:\n");
    printList(head);

    freeList(head);

    return 0;
}