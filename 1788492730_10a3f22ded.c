#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct Node {
    Person data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initializeList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    strcpy(newNode->data.name, person.name);
    newNode->data.age = person.age;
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

int main() {
    LinkedList list;
    initializeList(&list);

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};
    Person person3 = {"Charlie", 35};

    insertNode(&list, person1);
    insertNode(&list, person2);
    insertNode(&list, person3);

    printList(&list);

    return 0;
}