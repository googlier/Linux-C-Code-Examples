#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    int a[n];
    for(int i = 0; i < n; i++) {
        a[i] = rand() % 100 + 1;
    }
    int min = a[0];
    for(int i = 1; i < n; i++) {
        if(a[i] < min) {
            min = a[i];
        }
    }
    printf("The minimum element in the array is %d\n", min);
    return 0;
}