#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct Node {
    Person person;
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
    strcpy(newNode->person.name, person.name);
    newNode->person.age = person.age;
    newNode->next = list->head;
    list->head = newNode;
}

void displayList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("Name: %s, Age: %d\n", current->person.name, current->person.age);
        current = current->next;
    }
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

    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        Person person;
        snprintf(person.name, MAX_NAME_LENGTH, "Person%d", i);
        person.age = rand() % 100 + 1;
        insertNode(&list, person);
    }

    displayList(&list);

    freeList(&list);

    return 0;
}