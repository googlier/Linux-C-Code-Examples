#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int arr[MAX], n = rand() % 20 + 1;
    for(int i = 0; i < n; i++) arr[i] = rand() % 100;
    
    int min = arr[0];
    for(int i = 1; i < n; i++) {
        if(arr[i] < min) min = arr[i];
    }

    printf("Minimum element: %d\n", min);
    
    return 0;
}