#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. QUEUE NODE: Waitlist for a specific book
typedef struct WaitNode {
    int rollNo;
    char studentName[50];
    struct WaitNode *next;
} WaitNode;

// 2. BST NODE: Book in the library catalog
typedef struct BookNode {
    int bookID;
    char title[100];
    char author[60];
    int availableCopies;
    WaitNode *waitFront;
    WaitNode *waitRear;
    struct BookNode *left;
    struct BookNode *right;
} BookNode;

// 3. LINKED LIST NODE: Currently issued book record
typedef struct IssuedNode {
    int rollNo;
    char studentName[50];
    int bookID;
    char bookTitle[100];
    struct IssuedNode *next;
} IssuedNode;

// BST Operations (Catalog)
BookNode* createBookNode(int id, const char *title, const char *author, int copies);
BookNode* insertBook(BookNode *root, int id, const char *title, const char *author, int copies);
BookNode* searchBook(BookNode *root, int id);
void displayCatalog(BookNode *root);

// Queue Operations (Waitlist)
void enqueueWaitlist(BookNode *book, int rollNo, const char *studentName);
WaitNode* dequeueWaitlist(BookNode *book);
void displayWaitlist(BookNode *book);

// Linked List Operations (Issued Books Log)
void addIssuedRecord(IssuedNode **head, int rollNo, const char *studentName, int bookID, const char *bookTitle);
int removeIssuedRecord(IssuedNode **head, int rollNo, int bookID);
void displayIssuedBooks(IssuedNode *head);

// Combined Desk Workflows
void issueBookWorkflow(BookNode *root, IssuedNode **issuedHead, int bookID, int rollNo, const char *studentName);
void returnBookWorkflow(BookNode *root, IssuedNode **issuedHead, int bookID, int rollNo);

#endif