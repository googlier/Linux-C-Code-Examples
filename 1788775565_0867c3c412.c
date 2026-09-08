#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % MAX_NUM;
}

void* producer(void* arg) {
    while (1) {
        int num = generate_random_number();
        printf("Produced: %d\n", num);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        printf("Consumed: %d\n", generate_random_number());
        sleep(2);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t producer_thread, consumer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);
    return 0;
}