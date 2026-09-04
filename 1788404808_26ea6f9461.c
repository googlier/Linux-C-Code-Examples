#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;

int getInstance() {
    if(instance_count >= MAX_INSTANCE) {
        printf("Cannot create more than one instance\n");
        return -1;
    }
    instance_count++;
    return 1;
}

// Problem: Generate a random number between 1 and 100 and check if it is a prime number

int isPrime(int num) {
    if(num <= 1) return 0;
    for(int i = 2; i * i <= num; i++) {
        if(num % i == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;

    printf("Random number: %d\n", random_number);
    if(isPrime(random_number)) {
        printf("The number is prime\n");
    } else {
        printf("The number is not prime\n");
    }

    getInstance();

    return 0;
}