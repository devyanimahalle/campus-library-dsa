#include "library.h"

/* ================= BST OPERATIONS (BOOK CATALOG) ================= */

BookNode* createBookNode(int id, const char *title, const char *author, int copies) {
    BookNode *newNode = (BookNode*)malloc(sizeof(BookNode));
    newNode->bookID = id;
    strcpy(newNode->title, title);
    strcpy(newNode->author, author);
    newNode->availableCopies = copies;
    newNode->waitFront = NULL;
    newNode->waitRear = NULL;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BookNode* insertBook(BookNode *root, int id, const char *title, const char *author, int copies) {
    if (root == NULL) {
        return createBookNode(id, title, author, copies);
    }
    if (id < root->bookID) {
        root->left = insertBook(root->left, id, title, author, copies);
    } else if (id > root->bookID) {
        root->right = insertBook(root->right, id, title, author, copies);
    } else {
        // Book ID already exists: just add the new copies
        root->availableCopies += copies;
        printf("Book ID %d already exists. Added %d copies (Total available: %d).\n",
               id, copies, root->availableCopies);
    }
    return root;
}

BookNode* searchBook(BookNode *root, int id) {
    if (root == NULL || root->bookID == id) {
        return root;
    }
    if (id < root->bookID) {
        return searchBook(root->left, id);
    }
    return searchBook(root->right, id);
}

void displayCatalog(BookNode *root) {
    if (root == NULL) return;
    displayCatalog(root->left);
    printf("%-8d | %-32s | %-20s | Copies: %d\n",
           root->bookID, root->title, root->author, root->availableCopies);
    displayCatalog(root->right);
}

/* ================= QUEUE OPERATIONS (WAITLIST) ================= */

void enqueueWaitlist(BookNode *book, int rollNo, const char *studentName) {
    WaitNode *newWait = (WaitNode*)malloc(sizeof(WaitNode));
    newWait->rollNo = rollNo;
    strcpy(newWait->studentName, studentName);
    newWait->next = NULL;

    if (book->waitRear == NULL) {
        book->waitFront = book->waitRear = newWait;
    } else {
        book->waitRear->next = newWait;
        book->waitRear = newWait;
    }
}

WaitNode* dequeueWaitlist(BookNode *book) {
    if (book->waitFront == NULL) return NULL;

    WaitNode *temp = book->waitFront;
    book->waitFront = book->waitFront->next;

    if (book->waitFront == NULL) {
        book->waitRear = NULL;
    }
    return temp;
}

void displayWaitlist(BookNode *book) {
    if (book->waitFront == NULL) {
        printf("   Waitlist: Empty\n");
        return;
    }
    printf("   Waitlist (Front -> Rear): ");
    WaitNode *curr = book->waitFront;
    while (curr != NULL) {
        printf("[%d - %s]", curr->rollNo, curr->studentName);
        if (curr->next != NULL) printf(" -> ");
        curr = curr->next;
    }
    printf("\n");
}

/* ================= LINKED LIST OPERATIONS (ISSUED LOG) ================= */

void addIssuedRecord(IssuedNode **head, int rollNo, const char *studentName, int bookID, const char *bookTitle) {
    IssuedNode *newRecord = (IssuedNode*)malloc(sizeof(IssuedNode));
    newRecord->rollNo = rollNo;
    strcpy(newRecord->studentName, studentName);
    newRecord->bookID = bookID;
    strcpy(newRecord->bookTitle, bookTitle);
    newRecord->next = *head;
    *head = newRecord;
}

int removeIssuedRecord(IssuedNode **head, int rollNo, int bookID) {
    IssuedNode *curr = *head;
    IssuedNode *prev = NULL;

    while (curr != NULL) {
        if (curr->rollNo == rollNo && curr->bookID == bookID) {
            if (prev == NULL) {
                *head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            return 1; // Record found and removed
        }
        prev = curr;
        curr = curr->next;
    }
    return 0; // Matching record not found
}

void displayIssuedBooks(IssuedNode *head) {
    if (head == NULL) {
        printf("No books are currently issued.\n");
        return;
    }
    printf("\n--- Currently Issued Books ---\n");
    IssuedNode *curr = head;
    while (curr != NULL) {
        printf("Roll No: %-6d | Student: %-18s | Book ID: %-5d | Title: %s\n",
               curr->rollNo, curr->studentName, curr->bookID, curr->bookTitle);
        curr = curr->next;
    }
}

/* ================= COMBINED DESK WORKFLOWS ================= */

void issueBookWorkflow(BookNode *root, IssuedNode **issuedHead, int bookID, int rollNo, const char *studentName) {
    BookNode *book = searchBook(root, bookID);
    if (book == NULL) {
        printf("Error: Book ID %d not found in catalog.\n", bookID);
        return;
    }

    if (book->availableCopies > 0) {
        book->availableCopies--;
        addIssuedRecord(issuedHead, rollNo, studentName, book->bookID, book->title);
        printf("SUCCESS: Issued '%s' to %s (Roll No: %d). Remaining copies: %d\n",
               book->title, studentName, rollNo, book->availableCopies);
    } else {
        enqueueWaitlist(book, rollNo, studentName);
        printf("UNAVAILABLE: All copies of '%s' are checked out.\n", book->title);
        printf("Added %s (Roll No: %d) to the reservation waitlist queue.\n", studentName, rollNo);
    }
}

void returnBookWorkflow(BookNode *root, IssuedNode **issuedHead, int bookID, int rollNo) {
    BookNode *book = searchBook(root, bookID);
    if (book == NULL) {
        printf("Error: Book ID %d not found in catalog.\n", bookID);
        return;
    }

    if (!removeIssuedRecord(issuedHead, rollNo, bookID)) {
        printf("Error: No active issue record found for Roll No %d with Book ID %d.\n", rollNo, bookID);
        return;
    }

    printf("RETURNED: '%s' returned by Roll No %d.\n", book->title, rollNo);

    // Check if anyone is waiting in the Queue for this book
    WaitNode *nextStudent = dequeueWaitlist(book);
    if (nextStudent != NULL) {
        addIssuedRecord(issuedHead, nextStudent->rollNo, nextStudent->studentName, book->bookID, book->title);
        printf("AUTO-ISSUED FROM WAITLIST: Assigned directly to %s (Roll No: %d)!\n",
               nextStudent->studentName, nextStudent->rollNo);
        free(nextStudent);
    } else {
        book->availableCopies++;
        printf("Book returned to shelf. Available copies: %d\n", book->availableCopies);
    }
}