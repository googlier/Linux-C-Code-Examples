#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100
#define MIN_VALUE 1

int* get_random_number() {
    static int* random_number = NULL;
    if (random_number == NULL) {
        random_number = (int*)malloc(sizeof(int));
        *random_number = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
    }
    return random_number;
}

int main() {
    srand(time(NULL));
    int* random_num = get_random_number();
    printf("Random Number: %d\n", *random_num);
    return 0;
}