#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* factory_method(int choice) {
    if (choice == 1) {
        return (void*)malloc(sizeof(int));
    } else {
        return (void*)malloc(sizeof(char));
    }
}

void destroy_object(void* object, int choice) {
    if (choice == 1) {
        free((int*)object);
    } else {
        free((char*)object);
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    void* object = factory_method(choice);

    if (choice == 1) {
        int* int_obj = (int*)object;
        *int_obj = 42;
        printf("Random integer: %d\n", *int_obj);
    } else {
        char* char_obj = (char*)object;
        *char_obj = 'A';
        printf("Random character: %c\n", *char_obj);
    }

    destroy_object(object, choice);
    return 0;
}