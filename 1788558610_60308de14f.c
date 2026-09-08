#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    srand(time(NULL));
    int size = rand() % (MAX_SIZE - 10) + 10;
    int array[MAX_SIZE];
    
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    
    int max = array[0];
    for(int i = 1; i < size; i++) {
        if(array[i] > max) {
            max = array[i];
        }
    }
    
    printf("Max element: %d\n", max);
    
    return 0;
}