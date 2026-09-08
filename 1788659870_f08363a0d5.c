#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

int *get_instance() {
    static int instance[MAX];
    static int count = 0;
    if (count < MAX) {
        instance[count] = rand();
        count++;
        return &instance[count-1];
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    int *random_value = get_instance();
    if (random_value != NULL) {
        printf("Random value: %d\n", *random_value);
    } else {
        printf("Cannot generate more random values\n");
    }
    return 0;
}