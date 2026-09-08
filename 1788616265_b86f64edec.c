#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* observer_update(void* arg) {
    int* data = (int*)arg;
    *data += 1;
    printf("Data updated to: %d\n", *data);
    return NULL;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    printf("Initial data: %d\n", data);

    pthread_t thread;
    pthread_create(&thread, NULL, observer_update, &data);
    pthread_join(thread, NULL);

    return 0;
}