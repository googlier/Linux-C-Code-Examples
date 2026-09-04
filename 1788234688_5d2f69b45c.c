#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void append(LinkedList* list, int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* last = list->head;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = new_node;
    }
}

void shuffle(LinkedList* list) {
    srand(time(NULL));
    int n = 0;
    Node* current = list->head;
    while (current != NULL) {
        n++;
        current = current->next;
    }

    Node* arr[MAX];
    current = list->head;
    for (int i = 0; i < n; i++) {
        arr[i] = current;
        current = current->next;
    }

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node* temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    current = arr[0];
    for (int i = 1; i < n; i++) {
        current->next = arr[i];
        current = current->next;
    }
    current->next = NULL;
}

void print_list(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    for (int i = 1; i <= 10; i++) {
        append(&list, i);
    }

    shuffle(&list);

    print_list(&list);

    return 0;
}