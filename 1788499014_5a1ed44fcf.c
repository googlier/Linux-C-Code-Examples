#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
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

void insertAtEnd(LinkedList* list, Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data.name, person.name);
    newNode->data.age = person.age;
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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("Name: %s, Age: %d\n", temp->data.name, temp->data.age);
        temp = temp->next;
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};
    Person person3 = {"Charlie", 35};

    insertAtEnd(&list, person1);
    insertAtEnd(&list, person2);
    insertAtEnd(&list, person3);

    printList(&list);

    return 0;
}