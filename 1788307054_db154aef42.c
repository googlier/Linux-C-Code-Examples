#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberGenerator;

NumberGenerator* get_number_generator() {
    static NumberGenerator *instance = NULL;
    if (instance == NULL) {
        instance = (NumberGenerator*)malloc(sizeof(NumberGenerator));
        instance->count = 0;
        srand(time(NULL));
    }
    return instance;
}

int generate_number() {
    NumberGenerator *generator = get_number_generator();
    if (generator->count >= MAX_NUMBERS) {
        return -1;
    }
    int number = rand() % 100;
    generator->numbers[generator->count++] = number;
    return number;
}

// Problem: Generate and print 5 unique random numbers between 1 and 100

int main() {
    for (int i = 0; i < 5; ) {
        int number = generate_number();
        if (number != -1) {
            printf("%d ", number);
            i++;
        }
    }
    printf("\n");
    return 0;
}