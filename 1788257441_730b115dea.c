#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

typedef struct {
    int id;
    char name[MAX_LEN];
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

Employee* searchNode(LinkedList* list, int id) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.id == id) {
            return &current->data;
        }
        current = current->next;
    }
    return NULL;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initList(&list);

    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};

    insertNode(&list, emp1);
    insertNode(&list, emp2);

    Employee* result = searchNode(&list, 2);
    if (result != NULL) {
        printf("Found: %s\n", result->name);
    } else {
        printf("Not Found\n");
    }

    freeList(&list);

    return 0;
}