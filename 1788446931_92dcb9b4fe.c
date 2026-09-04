#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) return a / b;
    else return -1;
}

void set_strategy(Strategy* s, char op) {
    switch (op) {
        case '+': s->execute = add; break;
        case '-': s->execute = subtract; break;
        case '*': s->execute = multiply; break;
        case '/': s->execute = divide; break;
        default: s->execute = NULL; break;
    }
}

int main() {
    srand(time(NULL));
    int a = rand() % 100, b = rand() % 100;
    char op = (rand() % 4 == 0) ? '/' : (rand() % 2 == 0) ? '+' : (rand() % 2 == 0) ? '-' : '*';
    Strategy s;
    set_strategy(&s, op);
    if (s.execute) printf("%d %c %d = %d\n", a, op, b, s.execute(a, b));
    else printf("Invalid operation\n");
    return 0;
}