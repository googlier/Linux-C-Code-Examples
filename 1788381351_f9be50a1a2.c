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

Node* addNode(Node* head, int data) {
    if (head == NULL) return createNode(data);
    Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = createNode(data);
    return head;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void shuffleArray(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void reverseList(Node** head) {
    Node* prev = NULL;
    Node* current = *head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *head = prev;
}

int main() {
    int arr[MAX];
    for (int i = 0; i < MAX; i++) arr[i] = i + 1;
    shuffleArray(arr, MAX);
    Node* head = NULL;
    for (int i = 0; i < MAX; i++) head = addNode(head, arr[i]);
    printf("Original List: ");
    printList(head);
    reverseList(&head);
    printf("Reversed List: ");
    printList(head);
    return 0;
}