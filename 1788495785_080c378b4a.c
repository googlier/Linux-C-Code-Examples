#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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

Node* addNode(Node* head, int data) {
    if (head == NULL) {
        return createNode(data);
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = createNode(data);
    return head;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

Node* deleteNode(Node* head, int key) {
    if (head == NULL) {
        return head;
    }
    if (head->data == key) {
        Node* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    Node* temp = head;
    while (temp->next != NULL && temp->next->data != key) {
        temp = temp->next;
    }
    if (temp->next != NULL) {
        Node* nextNode = temp->next->next;
        free(temp->next);
        temp->next = nextNode;
    }
    return head;
}

int main() {
    srand(time(0));
    Node* head = NULL;
    int i;
    for (i = 0; i < 10; i++) {
        head = addNode(head, rand() % MAX_NUM);
    }
    printList(head);
    int key = rand() % MAX_NUM;
    printf("Deleting node with key %d\n", key);
    head = deleteNode(head, key);
    printList(head);
    return 0;
}