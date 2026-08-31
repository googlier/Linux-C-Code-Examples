#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[50];
} Product;

typedef struct {
    Product* products;
    int count;
    int capacity;
} Inventory;

void initializeInventory(Inventory* inv, int capacity) {
    inv->products = (Product*)malloc(capacity * sizeof(Product));
    inv->count = 0;
    inv->capacity = capacity;
}

void addProduct(Inventory* inv, int id, const char* name) {
    if (inv->count < inv->capacity) {
        inv->products[inv->count].id = id;
        strcpy(inv->products[inv->count].name, name);
        inv->count++;
    } else {
        printf("Inventory is full\n");
    }
}

void printInventory(Inventory* inv) {
    for (int i = 0; i < inv->count; i++) {
        printf("ID: %d, Name: %s\n", inv->products[i].id, inv->products[i].name);
    }
}

int main() {
    srand(time(NULL));
    Inventory inv;
    initializeInventory(&inv, 10);

    addProduct(&inv, 1, "Laptop");
    addProduct(&inv, 2, "Mouse");
    addProduct(&inv, 3, "Keyboard");
    addProduct(&inv, 4, "Monitor");
    addProduct(&inv, 5, "Speaker");
    addProduct(&inv, 6, "Webcam");
    addProduct(&inv, 7, "USB Cable");
    addProduct(&inv, 8, "External HDD");
    addProduct(&inv, 9, "Power Cable");
    addProduct(&inv, 10, "Headphones");

    printInventory(&inv);

    free(inv.products);

    return 0;
}