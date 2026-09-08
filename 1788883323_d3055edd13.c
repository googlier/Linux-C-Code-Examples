#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

void* Singleton(void* arg) {
    static int instance = 0;
    if (instance == 0) {
        instance = 1;
        return arg;
    } else {
        return NULL;
    }
}

void* Factory(void* arg, int size) {
    static void* instances[MAX] = {0};
    static int count = 0;
    if (count < size) {
        instances[count++] = arg;
        return arg;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        int* instance = (int*)Singleton((void*)10);
        if (instance != NULL) {
            printf("Singleton instance: %d\n", *instance);
        } else {
            printf("Singleton instance already created\n");
        }
    } else {
        int size = rand() % 10 + 1;
        int* instance = (int*)Factory((void*)size, size);
        if (instance != NULL) {
            printf("Factory instance created with size: %d\n", *instance);
        } else {
            printf("Factory limit reached\n");
        }
    }

    return 0;
}