#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generate_random_number() {
    return rand() % MAX + 1;
}

void* observer_update(void* arg) {
    int* number = (int*)arg;
    printf("Observed number: %d\n", *number);
    return NULL;
}

void* observer_factory(void* arg) {
    int* number = (int*)arg;
    *number = generate_random_number();
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t observer1, observer2;
    int number = 0;

    pthread_create(&observer1, NULL, observer_factory, &number);
    pthread_join(observer1, NULL);

    pthread_create(&observer2, NULL, observer_update, &number);
    pthread_join(observer2, NULL);

    return 0;
}