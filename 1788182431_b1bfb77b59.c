#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

typedef struct Node {
    Person data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void insertPerson(LinkedList* list, Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->data = person;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("Name: %s, Age: %d\n", current->data.name, current->data.age);
        current = current->next;
    }
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};
    Person person3 = {"Charlie", 35};

    insertPerson(&list, person1);
    insertPerson(&list, person2);
    insertPerson(&list, person3);

    printList(&list);

    freeList(&list);

    return 0;
}