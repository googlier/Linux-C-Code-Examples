#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    int arr[n];
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % 100 + 1;
    }

    int min = arr[0];
    for(int i = 1; i < n; i++) {
        if(arr[i] < min) {
            min = arr[i];
        }
    }

    printf("The minimum number is: %d\n", min);

    return 0;
}