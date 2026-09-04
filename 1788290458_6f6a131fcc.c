#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* singleton(void* instance) {
    static void* unique_instance = NULL;
    if (instance != NULL) {
        unique_instance = instance;
    }
    return unique_instance;
}

int* get_random_array() {
    static int array[ARRAY_SIZE];
    if (array[0] == 0) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            array[i] = rand() % 100;
        }
    }
    return array;
}

void print_array(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = get_random_array();
    print_array(array);
    int* instance = singleton(NULL);
    *instance = 100;
    printf("Singleton instance: %d\n", *singleton(instance));
    return 0;
}