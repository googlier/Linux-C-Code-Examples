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

Node* reverseList(Node* head) {
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

Node* mergeSortedList(Node* list1, Node* list2) {
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;
    if (list1->data <= list2->data) {
        list1->next = mergeSortedList(list1->next, list2);
        return list1;
    } else {
        list2->next = mergeSortedList(list1, list2->next);
        return list2;
    }
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Node* head1 = NULL;
    Node* head2 = NULL;

    for (int i = 0; i < 5; i++) {
        head1 = mergeSortedList(createNode(rand() % 100), head1);
    }

    for (int i = 0; i < 5; i++) {
        head2 = mergeSortedList(createNode(rand() % 100), head2);
    }

    printf("List 1: ");
    printList(head1);
    printf("List 2: ");
    printList(head2);

    Node* mergedList = mergeSortedList(head1, head2);

    printf("Merged List: ");
    printList(mergedList);

    return 0;
}