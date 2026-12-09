#include "library.h"

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    BookNode *catalogRoot = NULL;
    IssuedNode *issuedListHead = NULL;
    int choice, id, copies, rollNo;
    char title[100], author[60], studentName[50];

    // Pre-load sample books into the BST so you can test immediately
    catalogRoot = insertBook(catalogRoot, 105, "Data Structures Using C", "Reema Thareja", 2);
    catalogRoot = insertBook(catalogRoot, 102, "Operating System Concepts", "Silberschatz", 1);
    catalogRoot = insertBook(catalogRoot, 110, "Clean Code", "Robert C. Martin", 1);

    while (1) {
        printf("\n=============================================\n");
        printf("   CAMPUS LIBRARY BOOK CATALOG & ISSUE DESK  \n");
        printf("=============================================\n");
        printf("1. Add New Book to Catalog (BST Insert)\n");
        printf("2. Display Sorted Catalog (BST In-Order)\n");
        printf("3. Search Book & View Waitlist (BST + Queue)\n");
        printf("4. Issue Book to Student (BST + List/Queue)\n");
        printf("5. Return Book (List Delete + Queue Dequeue)\n");
        printf("6. View All Issued Books (Linked List)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("Enter Book ID (integer): ");
                scanf("%d", &id);
                clearInputBuffer();
                printf("Enter Book Title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;
                printf("Enter Author Name: ");
                fgets(author, sizeof(author), stdin);
                author[strcspn(author, "\n")] = 0;
                printf("Enter Number of Copies: ");
                scanf("%d", &copies);
                clearInputBuffer();

                catalogRoot = insertBook(catalogRoot, id, title, author, copies);
                printf("Book added to catalog.\n");
                break;

            case 2:
                printf("\n--- Library Catalog (Sorted by Book ID) ---\n");
                if (catalogRoot == NULL) {
                    printf("Catalog is empty.\n");
                } else {
                    displayCatalog(catalogRoot);
                }
                break;

            case 3:
                printf("Enter Book ID to search: ");
                scanf("%d", &id);
                clearInputBuffer();
                {
                    BookNode *found = searchBook(catalogRoot, id);
                    if (found == NULL) {
                        printf("Book ID %d not found.\n", id);
                    } else {
                        printf("\nFound: [%d] %s by %s | Available Copies: %d\n",
                               found->bookID, found->title, found->author, found->availableCopies);
                        displayWaitlist(found);
                    }
                }
                break;

            case 4:
                printf("Enter Book ID to issue: ");
                scanf("%d", &id);
                printf("Enter Student Roll No: ");
                scanf("%d", &rollNo);
                clearInputBuffer();
                printf("Enter Student Name: ");
                fgets(studentName, sizeof(studentName), stdin);
                studentName[strcspn(studentName, "\n")] = 0;

                issueBookWorkflow(catalogRoot, &issuedListHead, id, rollNo, studentName);
                break;

            case 5:
                printf("Enter Book ID being returned: ");
                scanf("%d", &id);
                printf("Enter Student Roll No returning the book: ");
                scanf("%d", &rollNo);
                clearInputBuffer();

                returnBookWorkflow(catalogRoot, &issuedListHead, id, rollNo);
                break;

            case 6:
                displayIssuedBooks(issuedListHead);
                break;

            case 0:
                printf("Exiting Library System. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}