#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 10

int values[MAX];
int currentIndex = -1;

int getValue() {
    if (currentIndex == -1) {
        srand(time(NULL));
        for (int i = 0; i < MAX; i++) {
            values[i] = rand() % 100;
        }
        currentIndex = 0;
    }
    return values[currentIndex++];
}

int main() {
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    printf("%d\n", getValue());
    return 0;
}