#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char data[MAX_LENGTH];
} String;

typedef struct Node {
    String str;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(String str) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->str.data, str.data);
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, String str) {
    Node* newNode = createNode(str);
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
        printf("%s\n", temp->str.data);
        temp = temp->next;
    }
}

void freeList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    String str1 = {"Hello"};
    String str2 = {"World"};
    String str3 = {"!"};

    append(&list, str1);
    append(&list, str2);
    append(&list, str3);

    printList(&list);

    freeList(&list);

    return 0;
}