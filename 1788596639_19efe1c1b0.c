#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float price;
} Product;

typedef struct Node {
    Product data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void init(LinkedList* list) {
    list->head = list->tail = NULL;
}

void addProduct(LinkedList* list, Product product) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = product;
    newNode->next = NULL;
    if (list->tail) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;
    }
    list->tail = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current) {
        printf("ID: %d, Name: %s, Price: %.2f\n", current->data.id, current->data.name, current->data.price);
        current = current->next;
    }
}

int main() {
    LinkedList products;
    init(&products);

    Product p1 = {1, "Laptop", 999.99};
    Product p2 = {2, "Mouse", 29.99};
    Product p3 = {3, "Keyboard", 49.99};

    addProduct(&products, p1);
    addProduct(&products, p2);
    addProduct(&products, p3);

    printList(&products);

    return 0;
}