#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

void* factory_method(const char* type) {
    if (strcmp(type, "fib") == 0) {
        int* array = malloc(SIZE * sizeof(int));
        memset(array, 0, SIZE * sizeof(int));
        array[0] = 0;
        array[1] = 1;
        for (int i = 2; i < SIZE; i++) {
            array[i] = array[i-1] + array[i-2];
        }
        return array;
    } else if (strcmp(type, "prime") == 0) {
        int* array = malloc(SIZE * sizeof(int));
        memset(array, 0, SIZE * sizeof(int));
        array[0] = 2;
        int count = 1;
        for (int num = 3; count < SIZE; num++) {
            int is_prime = 1;
            for (int i = 2; i * i <= num; i++) {
                if (num % i == 0) {
                    is_prime = 0;
                    break;
                }
            }
            if (is_prime) {
                array[count] = num;
                count++;
            }
        }
        return array;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    const char* types[] = {"fib", "prime"};
    const int num_types = sizeof(types) / sizeof(types[0]);
    int type_index = rand() % num_types;
    void* result = factory_method(types[type_index]);

    if (result != NULL) {
        if (strcmp(types[type_index], "fib") == 0) {
            printf("Fibonacci sequence: ");
            for (int i = 0; i < SIZE; i++) {
                printf("%d ", ((int*)result)[i]);
            }
            printf("\n");
        } else if (strcmp(types[type_index], "prime") == 0) {
            printf("Prime numbers: ");
            for (int i = 0; i < SIZE; i++) {
                printf("%d ", ((int*)result)[i]);
            }
            printf("\n");
        }
        free(result);
    }

    return 0;
}