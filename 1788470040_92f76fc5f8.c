#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void append(LinkedList* list, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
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

int partition(LinkedList* list, int low, int high) {
    Node* pivot = list->head;
    int i = low - 1;
    int j;
    Node* temp;
    Node* temp2;
    
    for (j = low; j < high; j++) {
        if (pivot->data > j) {
            i++;
            temp = list->head + i;
            temp2 = list->head + j;
            int temp_data = temp->data;
            temp->data = temp2->data;
            temp2->data = temp_data;
        }
    }
    temp = list->head + i;
    temp2 = list->head + high;
    int temp_data = temp->data;
    temp->data = temp2->data;
    temp2->data = temp_data;
    return i;
}

void quicksort(LinkedList* list, int low, int high) {
    if (low < high) {
        int pi = partition(list, low, high);
        quicksort(list, low, pi - 1);
        quicksort(list, pi + 1, high);
    }
}

int main() {
    LinkedList list;
    list.head = NULL;
    
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&list, rand() % 1000);
    }
    
    quicksort(&list, 0, ARRAY_SIZE - 1);
    
    Node* current = list.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    
    return 0;
}