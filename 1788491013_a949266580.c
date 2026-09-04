#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int* generate_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

int find_max(int* arr, int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

void* thread_function(void* arg) {
    int thread_id = *(int*)arg;
    int* arr = generate_array(SIZE);
    int max = find_max(arr, SIZE);
    printf("Thread %d max: %d\n", thread_id, max);
    free(arr);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[5];
    int thread_ids[5];
    for (int i = 0; i < 5; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, (void*)&thread_ids[i]);
    }
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}