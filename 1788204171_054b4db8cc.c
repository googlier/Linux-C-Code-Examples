#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

LinkedList* merge(LinkedList* list1, LinkedList* list2) {
    LinkedList* result = (LinkedList*)malloc(sizeof(LinkedList));
    result->head = NULL;

    Node* p = list1->head;
    Node* q = list2->head;

    while (p != NULL && q != NULL) {
        if (p->data < q->data) {
            append(result, p->data);
            p = p->next;
        } else {
            append(result, q->data);
            q = q->next;
        }
    }

    while (p != NULL) {
        append(result, p->data);
        p = p->next;
    }

    while (q != NULL) {
        append(result, q->data);
        q = q->next;
    }

    return result;
}

int main() {
    srand(time(NULL));

    LinkedList list1;
    LinkedList list2;

    list1.head = NULL;
    list2.head = NULL;

    for (int i = 0; i < 5; i++) {
        append(&list1, rand() % 100);
        append(&list2, rand() % 100);
    }

    printList(&list1);
    printList(&list2);

    LinkedList* mergedList = merge(&list1, &list2);

    printList(mergedList);

    return 0;
}