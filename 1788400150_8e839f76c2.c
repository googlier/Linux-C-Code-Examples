#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int age;
    char name[MAX_LEN];
} Person;

typedef struct Node {
    Person data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

Node* createNode(Person data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void addNode(List* list, Person data) {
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

void traverseList(List* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("Name: %s, Age: %d\n", temp->data.name, temp->data.age);
        temp = temp->next;
    }
}

void destroyList(List* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    srand(time(0));
    List list;
    list.head = NULL;

    for (int i = 0; i < 5; i++) {
        Person person;
        snprintf(person.name, MAX_LEN, "Person%d", i);
        person.age = rand() % 100 + 1;
        addNode(&list, person);
    }

    traverseList(&list);

    destroyList(&list);

    return 0;
}