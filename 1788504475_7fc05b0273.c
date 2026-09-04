#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int instance = 0;

int* create_instance() {
    if (instance == 0) {
        instance = 1;
        int* data = (int*)malloc(MAX * sizeof(int));
        for (int i = 0; i < MAX; i++) {
            data[i] = rand() % 100;
        }
        return data;
    } else {
        printf("Instance already created\n");
        return NULL;
    }
}

void destroy_instance(int* data) {
    if (data != NULL) {
        free(data);
        instance = 0;
    } else {
        printf("No instance to destroy\n");
    }
}

int main() {
    srand(time(NULL));
    int* data = create_instance();
    if (data != NULL) {
        printf("Random numbers: ");
        for (int i = 0; i < MAX; i++) {
            printf("%d ", data[i]);
        }
        printf("\n");
        destroy_instance(data);
    }
    return 0;
}