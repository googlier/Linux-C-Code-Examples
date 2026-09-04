#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Singleton Design Pattern
typedef struct {
    int data;
    int(*get_data)();
    void(*set_data)(int);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = 0;
        singleton_instance->get_data = NULL;
        singleton_instance->set_data = NULL;
    }
    return singleton_instance;
}

void set_data(int data) {
    singleton_instance->data = data;
}

int get_data() {
    return singleton_instance->data;
}

void initialize_singleton() {
    singleton_instance->get_data = get_data;
    singleton_instance->set_data = set_data;
}

// Problem: Generate a random string of a given length and print its reverse

int main() {
    srand(time(NULL));
    int length = rand() % MAX_LENGTH + 1;
    char* str = (char*)malloc(length * sizeof(char));
    for (int i = 0; i < length; i++) {
        str[i] = 'a' + rand() % 26;
    }
    printf("Original String: %s\n", str);

    initialize_singleton();
    set_data(length);
    int* ptr = (int*)malloc(sizeof(int));
    *ptr = length;
    singleton_instance->set_data = set_data;
    singleton_instance->get_data = get_data;

    char* reversed_str = (char*)malloc(length * sizeof(char));
    for (int i = 0; i < length; i++) {
        reversed_str[i] = str[length - 1 - i];
    }
    reversed_str[length] = '\0';
    printf("Reversed String: %s\n", reversed_str);

    free(str);
    free(reversed_str);
    return 0;
}