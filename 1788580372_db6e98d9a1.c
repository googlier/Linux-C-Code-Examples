#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;
    if (choice == 1) {
        int a, b;
        printf("Enter two numbers: ");
        scanf("%d %d", &a, &b);
        printf("Sum: %d\n", a + b);
    } else if (choice == 2) {
        int n, sum = 0;
        printf("Enter a number: ");
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) {
            sum += i;
        }
        printf("Sum of first %d natural numbers: %d\n", n, sum);
    } else {
        int n, factorial = 1;
        printf("Enter a number: ");
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) {
            factorial *= i;
        }
        printf("Factorial of %d: %d\n", n, factorial);
    }
    return 0;
}