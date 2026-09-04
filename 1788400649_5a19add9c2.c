#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

LinkedList* createList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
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

int main() {
    srand(time(0));
    LinkedList* list = createList();

    for (int i = 0; i < 5; i++) {
        Employee emp;
        emp.id = rand() % 100;
        sprintf(emp.name, "Employee%d", i + 1);
        insertNode(list, emp);
    }

    displayList(list);

    return 0;
}