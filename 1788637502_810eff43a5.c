#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int numbers[MAX];
    int i, j, temp;
    for(i = 0; i < MAX; i++) {
        numbers[i] = rand() % 1000;
    }
    for(i = 0; i < MAX - 1; i++) {
        for(j = i + 1; j < MAX; j++) {
            if(numbers[i] > numbers[j]) {
                temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }
    printf("Sorted numbers:\n");
    for(i = 0; i < MAX; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    return 0;
}