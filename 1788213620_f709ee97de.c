#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
    int age;
} Person;

typedef struct Node {
    Person data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = person;
    newNode->next = list->head;
    list->head = newNode;
}

Node* searchNode(LinkedList* list, int id) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void deleteNode(LinkedList* list, int id) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL) {
        if (current->data.id == id) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("ID: %d, Name: %s, Age: %d\n", current->data.id, current->data.name, current->data.age);
        current = current->next;
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Person person1 = {1, "Alice", 30};
    Person person2 = {2, "Bob", 25};
    Person person3 = {3, "Charlie", 35};

    insertNode(&list, person1);
    insertNode(&list, person2);
    insertNode(&list, person3);

    printList(&list);

    Node* found = searchNode(&list, 2);
    if (found != NULL) {
        printf("Found: ID: %d, Name: %s, Age: %d\n", found->data.id, found->data.name, found->data.age);
    } else {
        printf("Not found\n");
    }

    deleteNode(&list, 1);

    printList(&list);

    return 0;
}