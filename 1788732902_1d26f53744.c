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

Node* createNode(Employee data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertNode(LinkedList* list, Employee data) {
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

Employee searchNode(LinkedList* list, int id) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data.id == id) {
            return temp->data;
        }
        temp = temp->next;
    }
    Employee notFound = {-1, "Not Found"};
    return notFound;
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

    Employee found = searchNode(&list, 2);
    if (found.id != -1) {
        printf("Found: %d %s\n", found.id, found.name);
    } else {
        printf("Not Found\n");
    }

    return 0;
}