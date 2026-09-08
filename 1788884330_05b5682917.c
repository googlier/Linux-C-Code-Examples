#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generate_random)();
} RandomNumberGenerator;

RandomNumberGenerator* instance = NULL;

RandomNumberGenerator* get_random_number_generator() {
    if (instance == NULL) {
        instance = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        instance->generate_random = rand;
    }
    return instance;
}

void set_seed(int seed) {
    srand(seed);
}

int main() {
    set_seed(time(NULL));
    RandomNumberGenerator* rng = get_random_number_generator();
    rng->value = rng->generate_random() % MAX_NUM;
    printf("Random Number: %d\n", rng->value);
    return 0;
}