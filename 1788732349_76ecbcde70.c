#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static char* singleton_instance = NULL;

// Function to get the singleton instance
char* get_singleton_instance(const char* value) {
    if (singleton_instance == NULL) {
        singleton_instance = (char*)malloc(strlen(value) + 1);
        strcpy(singleton_instance, value);
    }
    return singleton_instance;
}

// Function to free the singleton instance
void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it as a singleton instance. Print the value when requested.

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    get_singleton_instance((char*)(&random_number));

    printf("Random Number: %d\n", *(int*)get_singleton_instance(NULL));

    free_singleton_instance();

    return 0;
}