#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
    ListNode *tail;
    int count;
} LinkedList;

void append(LinkedList *list, int value) {
    ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
    newNode->number = value;
    newNode->next = NULL;
    if (list->tail) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;
    }
    list->tail = newNode;
    list->count++;
}

int removeLast(LinkedList *list) {
    if (list->count == 0) {
        return -1;
    }
    int value = list->tail->number;
    if (list->count == 1) {
        free(list->tail);
        list->head = list->tail = NULL;
    } else {
        ListNode *current = list->head;
        while (current->next != list->tail) {
            current = current->next;
        }
        free(list->tail);
        current->next = NULL;
        list->tail = current;
    }
    list->count--;
    return value;
}

void printList(LinkedList *list) {
    ListNode *current = list->head;
    while (current) {
        printf("%d ", current->number);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list = {NULL, NULL, 0};
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }
    printf("Original list: ");
    printList(&list);
    for (int i = 0; i < 5; i++) {
        removeLast(&list);
    }
    printf("List after removal: ");
    printList(&list);
    return 0;
}