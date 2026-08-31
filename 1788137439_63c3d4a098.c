```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* factory(const char* type) {
    if (strcmp(type, "array") == 0) {
        return malloc(MAX * sizeof(int));
    } else if (strcmp(type, "linkedlist") == 0) {
        return malloc(sizeof(struct LinkedList));
    } else {
        return NULL;
    }
}

void* create_array() {
    return factory("array");
}

void* create_linkedlist() {
    return factory("linkedlist");
}

void destroy(void* obj, const char* type) {
    if (strcmp(type, "array") == 0) {
        free(obj);
    } else if (strcmp(type, "linkedlist") == 0) {
        // Assuming LinkedList has a destroy function
        // destroy_linkedlist(obj);
        free(obj);
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    void* obj;
    if (choice == 0) {
        obj = create_array();
        printf("Array created\n");
    } else {
        obj = create_linkedlist();
        printf("Linked list created\n");
    }

    // Perform operations on obj

    destroy(obj, choice ? "linkedlist" : "array");

    return 0;
}
```