#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Person data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void addNode(LinkedList* list, Person data) {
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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("Name: %s, Age: %d\n", temp->data.name, temp->data.age);
        temp = temp->next;
    }
}

void reverseList(LinkedList* list) {
    Node* prev = NULL;
    Node* current = list->head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 5; i++) {
        Person person;
        snprintf(person.name, MAX_NAME_LENGTH, "Person%d", i + 1);
        person.age = rand() % 100 + 1;
        addNode(&list, person);
    }

    printf("Original List:\n");
    printList(&list);

    reverseList(&list);

    printf("\nReversed List:\n");
    printList(&list);

    return 0;
}