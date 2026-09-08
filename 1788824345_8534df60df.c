#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    char title[100];
    char author[100];
    int year;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void add_book(Library *lib, char *title, char *author, int year) {
    if (lib->count < MAX_BOOKS) {
        strcpy(lib->books[lib->count].title, title);
        strcpy(lib->books[lib->count].author, author);
        lib->books[lib->count].year = year;
        lib->count++;
    } else {
        printf("Library is full!\n");
    }
}

void display_books(Library *lib) {
    for (int i = 0; i < lib->count; i++) {
        printf("Title: %s, Author: %s, Year: %d\n", lib->books[i].title, lib->books[i].author, lib->books[i].year);
    }
}

int main() {
    Library library = {0};
    add_book(&library, "1984", "George Orwell", 1949);
    add_book(&library, "To Kill a Mockingbird", "Harper Lee", 1960);
    add_book(&library, "The Great Gatsby", "F. Scott Fitzgerald", 1925);
    display_books(&library);
    return 0;
}