#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int array[size];
    
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    
    printf("\n");
    
    return 0;
}