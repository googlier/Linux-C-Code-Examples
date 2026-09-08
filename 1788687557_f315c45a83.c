#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Product;

typedef struct Node {
    Product data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, Product product) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = product;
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

Product findProductById(LinkedList* list, int id) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data.id == id) {
            return temp->data;
        }
        temp = temp->next;
    }
    Product notFound = {-1, "Not Found"};
    return notFound;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("ID: %d, Name: %s\n", temp->data.id, temp->data.name);
        temp = temp->next;
    }
}

int main() {
    LinkedList list;
    initList(&list);
    Product product1 = {1, "Laptop"};
    Product product2 = {2, "Mouse"};
    append(&list, product1);
    append(&list, product2);
    printList(&list);
    Product found = findProductById(&list, 1);
    printf("Found: ID: %d, Name: %s\n", found.id, found.name);
    return 0;
}