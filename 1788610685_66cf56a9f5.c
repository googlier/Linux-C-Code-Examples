#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
static int instance_count = 0;
static int* shared_data = NULL;

int* get_shared_data() {
    if (instance_count >= MAX_INSTANCE) {
        printf("Too many instances!\n");
        return NULL;
    }
    if (shared_data == NULL) {
        shared_data = (int*)malloc(sizeof(int));
        *shared_data = rand() % 100;
    }
    instance_count++;
    return shared_data;
}

int main() {
    srand(time(NULL));
    int* data1 = get_shared_data();
    int* data2 = get_shared_data();
    if (data1 != NULL && data2 != NULL) {
        printf("Data1: %d\nData2: %d\n", *data1, *data2);
        printf("Data1 == Data2: %s\n", (*data1 == *data2) ? "Yes" : "No");
    }
    return 0;
}