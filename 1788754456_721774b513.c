#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void addNode(List* list, int value) {
    Node* newNode = createNode(value);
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

void removeNode(List* list, int value) {
    Node* temp = list->head;
    Node* prev = NULL;

    while (temp != NULL) {
        if (temp->value == value) {
            if (prev == NULL) {
                list->head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

void printList(List* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    List list;
    list.head = NULL;

    for (int i = 0; i < SIZE; i++) {
        int value = rand() % 100;
        addNode(&list, value);
    }

    printf("Original list: ");
    printList(&list);

    removeNode(&list, rand() % 100);

    printf("List after removal: ");
    printList(&list);

    return 0;
}