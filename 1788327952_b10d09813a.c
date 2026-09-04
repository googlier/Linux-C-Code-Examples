#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* strategy(void* arg) {
    int num = *(int*)arg;
    printf("Processing number: %d\n", num);
    return NULL;
}

int main() {
    srand(time(NULL));
    int numbers[10];
    for (int i = 0; i < 10; i++) {
        numbers[i] = rand() % 100;
    }

    for (int i = 0; i < 10; i++) {
        pthread_t thread;
        pthread_create(&thread, NULL, strategy, &numbers[i]);
        pthread_join(thread, NULL);
    }

    return 0;
}