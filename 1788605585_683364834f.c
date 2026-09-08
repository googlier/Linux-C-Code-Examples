#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;

void* Singleton_get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(void*));
        if (singleton_instance == NULL) {
            exit(1);
        }
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        void* instance1 = Singleton_get_instance();
        void* instance2 = Singleton_get_instance();

        if (instance1 == instance2) {
            printf("Same instance\n");
        } else {
            printf("Different instances\n");
        }
    } else {
        void* instance = Singleton_get_instance();
        free(instance);
        printf("Instance freed\n");
    }

    return 0;
}