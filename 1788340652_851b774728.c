#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

Node* appendNode(Node* head, int data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node* insertNodeAt(Node* head, int data, int position) {
    if (position == 0) {
        Node* newNode = createNode(data);
        newNode->next = head;
        return newNode;
    }
    Node* temp = head;
    for (int i = 0; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        return head;
    }
    Node* newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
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

int main() {
    srand(time(0));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        int num = rand() % 100;
        head = appendNode(head, num);
    }
    printf("Original list: ");
    printList(head);

    int insertNum = rand() % 100;
    int insertPos = rand() % 11;
    head = insertNodeAt(head, insertNum, insertPos);
    printf("After inserting %d at position %d: ", insertNum, insertPos);
    printList(head);

    return 0;
}