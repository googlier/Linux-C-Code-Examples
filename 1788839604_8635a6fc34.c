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

Node* insert(Node* head, int data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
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

Node* mergeSortedList(Node* list1, Node* list2) {
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;

    Node* result = NULL;

    if (list1->data <= list2->data) {
        result = list1;
        result->next = mergeSortedList(list1->next, list2);
    } else {
        result = list2;
        result->next = mergeSortedList(list1, list2->next);
    }
    return result;
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    Node* list1 = NULL;
    Node* list2 = NULL;

    for (int i = 0; i < n; i++) {
        list1 = insert(list1, rand() % 100);
    }
    for (int i = 0; i < n; i++) {
        list2 = insert(list2, rand() % 100);
    }

    printf("List 1: ");
    printList(list1);
    printf("List 2: ");
    printList(list2);

    Node* mergedList = mergeSortedList(list1, list2);

    printf("Merged List: ");
    printList(mergedList);

    return 0;
}