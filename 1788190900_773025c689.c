#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int age;
} Person;

typedef struct Node {
    Person person;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->person = person;
    newNode->next = NULL;
    return newNode;
}

void insertNode(LinkedList* list, Person person) {
    Node* newNode = createNode(person);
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
        printf("ID: %d, Name: %s, Age: %d\n", temp->person.id, temp->person.name, temp->person.age);
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 5; i++) {
        Person person;
        person.id = i + 1;
        snprintf(person.name, MAX_SIZE, "Person%d", i + 1);
        person.age = rand() % 50 + 18;
        insertNode(&list, person);
    }

    printList(&list);

    return 0;
}