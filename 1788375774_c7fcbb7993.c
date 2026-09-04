#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(Node** head, int data) {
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

void displayList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void mergeSort(Node** head) {
    Node* first;
    Node* second;
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }
    split(*head, &first, &second);
    mergeSort(&first);
    mergeSort(&second);
    *head = merge(first, second);
}

Node* merge(Node* first, Node* second) {
    Node* result = NULL;
    if (first == NULL) {
        return second;
    }
    if (second == NULL) {
        return first;
    }
    if (first->data < second->data) {
        result = first;
        result->next = merge(first->next, second);
    } else {
        result = second;
        result->next = merge(first, second->next);
    }
    return result;
}

void split(Node* source, Node** front, Node** back) {
    Node* fast;
    Node* slow;
    slow = source;
    fast = source->next;
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

int main() {
    srand(time(NULL));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        append(&head, rand() % 100);
    }
    printf("Original list: ");
    displayList(head);
    mergeSort(&head);
    printf("Sorted list: ");
    displayList(head);
    return 0;
}