#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} RandomNumberGenerator;

RandomNumberGenerator* rng_singleton = NULL;

RandomNumberGenerator* get_random_number_generator() {
    if (rng_singleton == NULL) {
        rng_singleton = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        rng_singleton->count = 0;
    }
    return rng_singleton;
}

void add_number(int number) {
    RandomNumberGenerator* rng = get_random_number_generator();
    if (rng->count < MAX_NUMBERS) {
        rng->numbers[rng->count] = number;
        rng->count++;
    }
}

int get_random_number() {
    RandomNumberGenerator* rng = get_random_number_generator();
    if (rng->count > 0) {
        int index = rand() % rng->count;
        return rng->numbers[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    add_number(1);
    add_number(2);
    add_number(3);

    int random_number = get_random_number();
    printf("Random number: %d\n", random_number);

    return 0;
}