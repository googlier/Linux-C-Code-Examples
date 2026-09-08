#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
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

Node* search(LinkedList* list, int data) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data == data) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void delete(LinkedList* list, int data) {
    Node* temp = list->head;
    Node* prev = NULL;
    if (temp != NULL && temp->data == data) {
        list->head = temp->next;
        free(temp);
        return;
    }
    while (temp != NULL && temp->data != data) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return;
    prev->next = temp->next;
    free(temp);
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
    srand(time(0));
    LinkedList list;
    list.head = NULL;
    int i, num;

    for (i = 0; i < 10; i++) {
        num = rand() % 100;
        append(&list, num);
    }

    printf("Original list: ");
    printList(&list);

    int searchNum = rand() % 100;
    Node* result = search(&list, searchNum);
    if (result != NULL) {
        printf("Found %d in the list\n", searchNum);
    } else {
        printf("%d not found in the list\n", searchNum);
    }

    int deleteNum = rand() % 100;
    delete(&list, deleteNum);
    printf("List after deleting %d: ", deleteNum);
    printList(&list);

    return 0;
}