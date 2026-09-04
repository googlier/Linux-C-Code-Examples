#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(0));
    int num = rand() % MAX_NUM + 1;
    printf("Random number between 1 and %d: %d\n", MAX_NUM, num);
    return 0;
}