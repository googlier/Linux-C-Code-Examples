#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void insertAtEnd(List* list, Data data) {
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

void printList(List* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data.value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Data data;
        data.value = rand() % 100;
        insertAtEnd(&list, data);
    }

    printList(&list);

    return 0;
}