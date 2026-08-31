#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton* s, int data) {
    s->data = data;
}

int getData(Singleton* s) {
    return s->data;
}

// Problem: Implement a function that returns the sum of the first n prime numbers

int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int sumOfPrimes(int n) {
    Singleton* s = getInstance();
    int sum = 0, count = 0, num = 2;
    while (count < n) {
        if (isPrime(num)) {
            sum += num;
            count++;
        }
        num++;
    }
    setData(s, sum);
    return getData(s);
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1; // Generate a random number between 1 and 10
    int result = sumOfPrimes(n);
    printf("The sum of the first %d prime numbers is: %d\n", n, result);
    return 0;
}