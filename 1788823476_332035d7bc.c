#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Employee;

typedef struct Node {
    Employee data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, Employee emp) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = emp;
    newNode->next = list->head;
    list->head = newNode;
}

void displayList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("ID: %d, Name: %s\n", temp->data.id, temp->data.name);
        temp = temp->next;
    }
}

void destroyList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};
    Employee emp3 = {3, "Charlie"};

    insertNode(&list, emp1);
    insertNode(&list, emp2);
    insertNode(&list, emp3);

    displayList(&list);

    destroyList(&list);

    return 0;
}