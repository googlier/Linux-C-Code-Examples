#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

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

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = person;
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

void displayList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("Name: %s, Age: %d\n", temp->data.name, temp->data.age);
        temp = temp->next;
    }
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};
    Person person3 = {"Charlie", 35};

    append(&list, person1);
    append(&list, person2);
    append(&list, person3);

    displayList(&list);

    return 0;
}