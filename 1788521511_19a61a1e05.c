#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_object(int type) {
    if (type == 1) {
        return (void*)malloc(sizeof(int));
    } else if (type == 2) {
        return (void*)malloc(sizeof(char));
    } else {
        return NULL;
    }
}

void initialize_object(void* obj, int type) {
    if (type == 1) {
        *((int*)obj) = rand() % 100;
    } else if (type == 2) {
        *((char*)obj) = (char)('A' + rand() % 26);
    }
}

void destroy_object(void* obj, int type) {
    if (type == 1) {
        free((int*)obj);
    } else if (type == 2) {
        free((char*)obj);
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    void* my_obj = create_object(choice);
    initialize_object(my_obj, choice);

    if (choice == 1) {
        printf("Integer value: %d\n", *((int*)my_obj));
    } else if (choice == 2) {
        printf("Character value: %c\n", *((char*)my_obj));
    }

    destroy_object(my_obj, choice);
    return 0;
}