#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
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

Node* createNode(Employee emp) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = emp;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, Employee emp) {
    Node* newNode = createNode(emp);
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
        printf("ID: %d, Name: %s\n", temp->data.id, temp->data.name);
        temp = temp->next;
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};
    Employee emp3 = {3, "Charlie"};

    append(&list, emp1);
    append(&list, emp2);
    append(&list, emp3);

    printList(&list);

    return 0;
}