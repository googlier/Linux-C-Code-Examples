#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* factory(const char* type) {
    if (strcmp(type, "ARRAY") == 0) {
        return malloc(SIZE * sizeof(int));
    } else if (strcmp(type, "LINKEDLIST") == 0) {
        struct Node {
            int data;
            struct Node* next;
        };
        return malloc(sizeof(struct Node));
    }
    return NULL;
}

void initialize(void* obj, const char* type) {
    if (strcmp(type, "ARRAY") == 0) {
        int* array = (int*)obj;
        for (int i = 0; i < SIZE; i++) {
            array[i] = rand() % 100;
        }
    } else if (strcmp(type, "LINKEDLIST") == 0) {
        struct Node* node = (struct Node*)obj;
        node->data = rand() % 100;
        node->next = NULL;
    }
}

void display(void* obj, const char* type) {
    if (strcmp(type, "ARRAY") == 0) {
        int* array = (int*)obj;
        for (int i = 0; i < SIZE; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
    } else if (strcmp(type, "LINKEDLIST") == 0) {
        struct Node* node = (struct Node*)obj;
        while (node != NULL) {
            printf("%d ", node->data);
            node = node->next;
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    void* myObject = factory("ARRAY");
    initialize(myObject, "ARRAY");
    display(myObject, "ARRAY");
    free(myObject);

    myObject = factory("LINKEDLIST");
    initialize(myObject, "LINKEDLIST");
    display(myObject, "LINKEDLIST");
    free(myObject);

    return 0;
}