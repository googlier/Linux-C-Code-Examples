#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void append(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void display(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

LinkedList* merge(LinkedList* list1, LinkedList* list2) {
    LinkedList* result = (LinkedList*)malloc(sizeof(LinkedList));
    result->head = NULL;
    Node* temp1 = list1->head;
    Node* temp2 = list2->head;
    while (temp1 != NULL && temp2 != NULL) {
        if (temp1->data <= temp2->data) {
            append(result, temp1->data);
            temp1 = temp1->next;
        } else {
            append(result, temp2->data);
            temp2 = temp2->next;
        }
    }
    while (temp1 != NULL) {
        append(result, temp1->data);
        temp1 = temp1->next;
    }
    while (temp2 != NULL) {
        append(result, temp2->data);
        temp2 = temp2->next;
    }
    return result;
}

int main() {
    srand(time(0));
    LinkedList* list1 = (LinkedList*)malloc(sizeof(LinkedList));
    LinkedList* list2 = (LinkedList*)malloc(sizeof(LinkedList));
    list1->head = NULL;
    list2->head = NULL;
    for (int i = 0; i < 5; i++) {
        append(list1, rand() % 100);
        append(list2, rand() % 100);
    }
    printf("List 1: ");
    display(list1);
    printf("List 2: ");
    display(list2);
    LinkedList* mergedList = merge(list1, list2);
    printf("Merged List: ");
    display(mergedList);
    return 0;
}