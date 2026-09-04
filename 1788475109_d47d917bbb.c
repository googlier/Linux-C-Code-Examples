#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char* name;
} Employee;

typedef struct Node {
    Employee data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

Node* createNode(Employee emp) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = emp;
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(LinkedList* list, Employee emp) {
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

void displayList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("ID: %d, Name: %s\n", temp->data.id, temp->data.name);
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
    srand(time(NULL));
    LinkedList list = {NULL};

    for (int i = 0; i < 10; i++) {
        Employee emp = {i, (char*)malloc(20 * sizeof(char))};
        sprintf(emp.name, "Employee%d", i);
        insertAtEnd(&list, emp);
    }

    displayList(&list);

    freeList(&list);

    return 0;
}