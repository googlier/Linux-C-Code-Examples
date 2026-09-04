#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertNode(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Node* mergeLists(Node* head1, Node* head2) {
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    Node* dummy = (Node*)malloc(sizeof(Node));
    dummy->next = NULL;
    Node* tail = dummy;

    while (head1 != NULL && head2 != NULL) {
        if (head1->data < head2->data) {
            tail->next = head1;
            head1 = head1->next;
        } else {
            tail->next = head2;
            head2 = head2->next;
        }
        tail = tail->next;
    }

    if (head1 != NULL) tail->next = head1;
    if (head2 != NULL) tail->next = head2;

    Node* mergedHead = dummy->next;
    free(dummy);
    return mergedHead;
}

int main() {
    srand(time(0));

    Node* head1 = NULL;
    Node* head2 = NULL;

    for (int i = 0; i < MAX / 2; i++) {
        insertNode(&head1, rand() % 100);
    }

    for (int i = 0; i < MAX / 2; i++) {
        insertNode(&head2, rand() % 100);
    }

    head1 = mergeLists(head1, head2);

    while (head1 != NULL) {
        printf("%d ", head1->data);
        head1 = head1->next;
    }

    return 0;
}