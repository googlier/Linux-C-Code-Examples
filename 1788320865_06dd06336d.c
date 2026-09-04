#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory design pattern for creating random numbers
typedef struct {
    int (*create)(void);
} RandomNumberFactory;

int createRandomNumber(void) {
    return rand() % 100;
}

RandomNumberFactory factory = {createRandomNumber};

int main() {
    srand(time(NULL));

    int numbers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        numbers[i] = factory.create();
    }

    int min = numbers[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (numbers[i] < min) {
            min = numbers[i];
        }
    }

    printf("Minimum number: %d\n", min);

    return 0;
}