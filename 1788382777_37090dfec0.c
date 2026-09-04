#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* observer_update(void* data) {
    int* value = (int*)data;
    *value += 1;
    return NULL;
}

void* observable_notify(void* data, int (*update_func)(void*)) {
    int* values = (int*)data;
    for (int i = 0; i < SIZE; i++) {
        update_func(&values[i]);
    }
    return NULL;
}

void* observable_create() {
    int* values = (int*)malloc(SIZE * sizeof(int));
    for (int i = 0; i < SIZE; i++) {
        values[i] = i;
    }
    return values;
}

void observable_destroy(void* data) {
    free(data);
}

int main() {
    srand(time(NULL));

    int* observable = (int*)observable_create();

    for (int i = 0; i < 5; i++) {
        observable_notify(observable, observer_update);
    }

    printf("Values: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", observable[i]);
    }
    printf("\n");

    observable_destroy(observable);

    return 0;
}