#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
    int weight;
} Item;

typedef struct {
    Item items[ARRAY_SIZE];
    int itemCount;
} Knapsack;

void initKnapsack(Knapsack *k, int maxWeight) {
    k->itemCount = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        k->items[i].value = rand() % 100 + 1;
        k->items[i].weight = rand() % 10 + 1;
        if (k->items[i].weight > maxWeight) {
            k->items[i].weight = maxWeight;
        }
    }
}

int knapsack(int maxWeight, Knapsack *k, int *dp) {
    for (int i = 0; i <= maxWeight; i++) {
        dp[i] = 0;
    }

    for (int i = 0; i < k->itemCount; i++) {
        for (int j = maxWeight; j >= k->items[i].weight; j--) {
            dp[j] = (dp[j] > dp[j - k->items[i].weight] + k->items[i].value) ? dp[j] : dp[j - k->items[i].weight] + k->items[i].value;
        }
    }

    return dp[maxWeight];
}

int main() {
    srand(time(0));

    Knapsack k;
    int maxWeight = 30;
    int dp[maxWeight + 1];

    initKnapsack(&k, maxWeight);
    int result = knapsack(maxWeight, &k, dp);

    printf("Maximum value in Knapsack: %d\n", result);

    return 0;
}