#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    Node* tail;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->head = list->tail = NULL;
    list->size = 0;
}

void addNode(LinkedList* list, Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = person;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
}

void traverseList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("ID: %d, Name: %s, Age: %d\n", current->data.id, current->data.name, current->data.age);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Person person;
        person.id = i + 1;
        snprintf(person.name, sizeof(person.name), "Person%d", i + 1);
        person.age = rand() % 50 + 20;
        addNode(&list, person);
    }

    traverseList(&list);

    return 0;
}