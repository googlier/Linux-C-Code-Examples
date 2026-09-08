#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    if (choice == 0) {
        int a = rand() % 100;
        int b = rand() % 100;
        printf("Problem: Find the sum of %d and %d\n", a, b);
        int result;
        scanf("%d", &result);
        if (result == a + b) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %d\n", a + b);
        }
    } else if (choice == 1) {
        int a = rand() % 100;
        printf("Problem: Is %d even or odd?\n", a);
        char answer[10];
        scanf("%s", answer);
        if ((a % 2 == 0 && strcmp(answer, "even") == 0) || (a % 2 != 0 && strcmp(answer, "odd") == 0)) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s\n", a % 2 == 0 ? "even" : "odd");
        }
    } else {
        int n = rand() % 10 + 1;
        printf("Problem: Find the factorial of %d\n", n);
        int fact = 1;
        for (int i = 1; i <= n; i++) {
            fact *= i;
        }
        int result;
        scanf("%d", &result);
        if (result == fact) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %d\n", fact);
        }
    }
    return 0;
}