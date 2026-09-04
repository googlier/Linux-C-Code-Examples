#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initialize(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

Node* findMiddle(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initialize(&list);

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original list: ");
    printList(&list);

    Node* middleNode = findMiddle(&list);
    if (middleNode != NULL) {
        printf("Middle element: %d\n", middleNode->data);
    } else {
        printf("List is empty\n");
    }

    return 0;
}