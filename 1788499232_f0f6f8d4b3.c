#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_random_number(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

void* thread_function(void* arg) {
    int* result = (int*)malloc(sizeof(int));
    *result = generate_random_number(1, 100);
    printf("Thread generated number: %d\n", *result);
    pthread_exit((void*)result);
}

int main() {
    srand(time(NULL));
    pthread_t thread;
    int* thread_result;

    pthread_create(&thread, NULL, thread_function, NULL);
    pthread_join(thread, (void**)&thread_result);

    printf("Main thread received number: %d\n", *thread_result);
    free(thread_result);

    return 0;
}