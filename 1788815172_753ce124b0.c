#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

typedef struct Node {
    Person data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, Person person) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = person;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_list(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("Name: %s, Age: %d\n", current->data.name, current->data.age);
        current = current->next;
    }
}

int main() {
    LinkedList list;
    list.head = NULL;

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};
    Person person3 = {"Charlie", 35};

    append(&list, person1);
    append(&list, person2);
    append(&list, person3);

    print_list(&list);

    return 0;
}