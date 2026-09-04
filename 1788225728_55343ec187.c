#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

Node* createNode(Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(Node** head, Data data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

Node* mergeSort(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* slow = head;
    Node* fast = head->next;
    Node* prev = NULL;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            prev = slow;
            slow = slow->next;
            fast = fast->next;
        }
    }

    prev->next = NULL;

    Node* left = mergeSort(head);
    Node* right = mergeSort(slow);

    return merge(left, right);
}

Node* merge(Node* left, Node* right) {
    Node* result = NULL;

    if (left == NULL) {
        return right;
    }
    if (right == NULL) {
        return left;
    }

    if (left->data.value < right->data.value) {
        result = left;
        result->next = merge(left->next, right);
    } else {
        result = right;
        result->next = merge(left, right->next);
    }

    return result;
}

int main() {
    srand(time(0));

    Node* head = NULL;

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        append(&head, data);
    }

    printf("Original List:\n");
    printList(head);

    head = mergeSort(head);

    printf("Sorted List:\n");
    printList(head);

    return 0;
}