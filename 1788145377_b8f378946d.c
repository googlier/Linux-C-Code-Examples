#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* factory(int type) {
    if (type == 0) {
        int* array = malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            array[i] = rand() % 100;
        }
        return array;
    } else if (type == 1) {
        char** strings = malloc(ARRAY_SIZE * sizeof(char*));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            strings[i] = malloc(10 * sizeof(char));
            snprintf(strings[i], 10, "String %d", i);
        }
        return strings;
    } else {
        return NULL;
    }
}

void destroy(void* object, int type) {
    if (type == 0) {
        free(object);
    } else if (type == 1) {
        char** strings = (char**)object;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            free(strings[i]);
        }
        free(strings);
    }
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    void* object = factory(choice);

    if (object != NULL) {
        if (choice == 0) {
            int* array = (int*)object;
            for (int i = 0; i < ARRAY_SIZE; i++) {
                printf("%d ", array[i]);
            }
            printf("\n");
        } else if (choice == 1) {
            char** strings = (char**)object;
            for (int i = 0; i < ARRAY_SIZE; i++) {
                printf("%s ", strings[i]);
            }
            printf("\n");
        }
    }

    destroy(object, choice);

    return 0;
}