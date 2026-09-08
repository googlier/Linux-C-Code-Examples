#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    return newNode;
}

void append(List* list, int data) {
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

void printList(List* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void insertAt(List* list, int data, int position) {
    Node* newNode = createNode(data);
    if (position == 0) {
        newNode->next = list->head;
        list->head = newNode;
    } else {
        Node* temp = list->head;
        for (int i = 0; i < position - 1; i++) {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
    }
}

int main() {
    srand(time(0));
    List list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    insertAt(&list, 50, 5);

    printf("List after insertion: ");
    printList(&list);

    return 0;
}