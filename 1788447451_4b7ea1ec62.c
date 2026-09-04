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

Node* createNode(Person person) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = person;
    newNode->next = NULL;
    return newNode;
}

void insertNode(Node** head, Person person) {
    Node* newNode = createNode(person);
    newNode->next = *head;
    *head = newNode;
}

void displayList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("ID: %d, Name: %s, Age: %d\n", current->data.id, current->data.name, current->data.age);
        current = current->next;
    }
}

int main() {
    srand(time(0));
    Node* head = NULL;

    Person people[] = {
        {1, "Alice", 25},
        {2, "Bob", 30},
        {3, "Charlie", 35}
    };

    for (int i = 0; i < 3; i++) {
        insertNode(&head, people[i]);
    }

    displayList(head);

    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}