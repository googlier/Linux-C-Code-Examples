#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(0));
    int random_num = rand() % MAX_NUM;
    printf("Random number between 0 and %d: %d\n", MAX_NUM - 1, random_num);
    return 0;
}