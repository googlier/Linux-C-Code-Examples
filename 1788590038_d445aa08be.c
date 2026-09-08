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

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, int data) {
    Node* newNode = createNode(data);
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

void shuffle(LinkedList* list) {
    srand(time(0));
    Node* temp = list->head;
    int len = 0;
    while (temp != NULL) {
        len++;
        temp = temp->next;
    }
    temp = list->head;
    for (int i = 0; i < len; i++) {
        int j = rand() % (len - i) + i;
        Node* temp2 = list->head;
        for (int k = 0; k < j; k++) {
            temp2 = temp2->next;
        }
        int tempData = temp->data;
        temp->data = temp2->data;
        temp2->data = tempData;
        temp = temp->next;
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

int main() {
    LinkedList list;
    list.head = NULL;
    append(&list, 1);
    append(&list, 2);
    append(&list, 3);
    append(&list, 4);
    append(&list, 5);
    shuffle(&list);
    printList(&list);
    return 0;
}