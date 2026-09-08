#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(NULL));
    int num1 = rand() % MAX_NUM;
    int num2 = rand() % MAX_NUM;
    
    int result = num1 + num2;
    
    printf("Result: %d\n", result);
    
    return 0;
}