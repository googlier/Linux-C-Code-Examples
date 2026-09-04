#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* Allocator(size_t size) {
    return malloc(size);
}

void Free(void* ptr) {
    free(ptr);
}

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} List;

List* CreateList() {
    List* list = (List*)Allocator(sizeof(List));
    list->nodes = (Node*)Allocator(ARRAY_SIZE * sizeof(Node));
    list->size = 0;
    list->capacity = ARRAY_SIZE;
    return list;
}

void Add(List* list, int value) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)Allocator(list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = value;
    list->size++;
}

void PrintList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void DestroyList(List* list) {
    Free(list->nodes);
    Free(list);
}

int main() {
    srand(time(NULL));
    List* myList = CreateList();
    for (int i = 0; i < 10; i++) {
        Add(myList, rand() % 100);
    }
    PrintList(myList);
    DestroyList(myList);
    return 0;
}