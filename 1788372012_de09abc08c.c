#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *name;
    int age;
} Person;

typedef struct Node {
    Person *data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void appendNode(LinkedList *list, Person *data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void freeLinkedList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp->data);
        free(temp);
    }
    free(list);
}

int main() {
    srand(time(NULL));

    LinkedList *list = createLinkedList();

    for (int i = 0; i < 5; i++) {
        Person *person = (Person*)malloc(sizeof(Person));
        person->name = (char*)malloc(MAX_STR_LEN * sizeof(char));
        sprintf(person->name, "Person%d", i);
        person->age = rand() % 100 + 1;
        appendNode(list, person);
    }

    Node *current = list->head;
    while (current != NULL) {
        printf("Name: %s, Age: %d\n", current->data->name, current->data->age);
        current = current->next;
    }

    freeLinkedList(list);

    return 0;
}