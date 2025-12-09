#include <iostream>
#include <limits>
#include "Library.h"

using namespace std;

// Function prototypes
void displayMainMenu();
void displayAdminMenu();
void displaySortingMenu();
void displaySearchMenu();
void clearScreen();
void pauseScreen();

// Global library object
Library library;

int main() {
    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║            LIBRARY MANAGEMENT SYSTEM v1.0              ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
    
    // Initialize sample books
    library.initializeSampleBooks();
    
    int choice;
    bool running = true;
    
    while (running) {
        displayMainMenu();
        cout << "\nEnter your choice (0-9): ";
        
        // Input validation
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number." << endl;
            pauseScreen();
            continue;
        }
        
        clearScreen();
        
        switch (choice) {
            case 0: // Exit
                cout << "\nThank you for using Library Management System!" << endl;
                cout << "Goodbye!" << endl;
                running = false;
                break;
                
            case 1: // Display all books
                library.displayAllBooks();
                pauseScreen();
                break;
                
            case 2: // Borrow a book
                {
                    string isbn;
                    cout << "\n══════════════════════════════════════" << endl;
                    cout << "           BORROW A BOOK" << endl;
                    cout << "══════════════════════════════════════" << endl;
                    cout << "Enter ISBN of the book to borrow: ";
                    cin >> isbn;
                    library.borrowBook(isbn);
                    pauseScreen();
                }
                break;
                
            case 3: // Return a book
                {
                    string isbn;
                    cout << "\n══════════════════════════════════════" << endl;
                    cout << "           RETURN A BOOK" << endl;
                    cout << "══════════════════════════════════════" << endl;
                    cout << "Enter ISBN of the book to return: ";
                    cin >> isbn;
                    library.returnBook(isbn);
                    pauseScreen();
                }
                break;
                
            case 4: // Display available books
                library.displayAvailableBooks();
                pauseScreen();
                break;
                
            case 5: // Display borrowed books
                library.displayBorrowedBooks();
                pauseScreen();
                break;
                
            case 6: // Admin menu
                {
                    int adminChoice;
                    do {
                        displayAdminMenu();
                        cout << "\nEnter admin choice (0-4): ";
                        cin >> adminChoice;
                        
                        clearScreen();
                        
                        switch (adminChoice) {
                            case 1: // Add new book
                                {
                                    string title, author, isbn, date;
                                    bool available;
                                    
                                    cout << "\n══════════════════════════════════════" << endl;
                                    cout << "           ADD NEW BOOK" << endl;
                                    cout << "══════════════════════════════════════" << endl;
                                    
                                    cin.ignore();
                                    cout << "Enter title: ";
                                    getline(cin, title);
                                    
                                    cout << "Enter author: ";
                                    getline(cin, author);
                                    
                                    cout << "Enter ISBN: ";
                                    cin >> isbn;
                                    
                                    cout << "Is available? (1 for Yes, 0 for No): ";
                                    cin >> available;
                                    
                                    cout << "Enter date added (YYYY-MM-DD): ";
                                    cin >> date;
                                    
                                    try {
                                        Book newBook(title, author, isbn, available, date);
                                        library.addBook(newBook);
                                    } catch (const exception& e) {
                                        cout << "Error: " << e.what() << endl;
                                    }
                                }
                                break;
                                
                            case 2: // Remove book
                                {
                                    string isbn;
                                    cout << "Enter ISBN of book to remove: ";
                                    cin >> isbn;
                                    library.removeBook(isbn);
                                }
                                break;
                                
                            case 3: // Sorting menu
                                {
                                    int sortChoice;
                                    displaySortingMenu();
                                    cout << "\nEnter sorting choice: ";
                                    cin >> sortChoice;
                                    
                                    switch (sortChoice) {
                                        case 1: library.sortBooksByISBN(); break;
                                        case 2: library.sortBooksByTitle(); break;
                                        case 3: library.sortBooksByAuthor(); break;
                                        default: cout << "Invalid choice!" << endl;
                                    }
                                }
                                break;
                                
                            case 4: // Search menu
                                {
                                    int searchChoice;
                                    displaySearchMenu();
                                    cout << "\nEnter search choice: ";
                                    cin >> searchChoice;
                                    
                                    string query;
                                    cin.ignore();
                                    
                                    switch (searchChoice) {
                                        case 1: // Search by ISBN
                                            cout << "Enter ISBN to search: ";
                                            getline(cin, query);
                                            {
                                                Book* book = library.findBookByISBN(query);
                                                if (book != nullptr) {
                                                    cout << "\nBook found:" << endl;
                                                    book->displayBookDetails();
                                                } else {
                                                    cout << "Book not found!" << endl;
                                                }
                                            }
                                            break;
                                            
                                        case 2: // Search by title
                                            cout << "Enter title to search: ";
                                            getline(cin, query);
                                            {
                                                auto results = library.findBooksByTitle(query);
                                                if (!results.empty()) {
                                                    cout << "\nFound " << results.size() << " book(s):" << endl;
                                                    for (const auto& book : results) {
                                                        book.displayBookDetails();
                                                    }
                                                } else {
                                                    cout << "No books found!" << endl;
                                                }
                                            }
                                            break;
                                            
                                        case 3: // Search by author
                                            cout << "Enter author to search: ";
                                            getline(cin, query);
                                            {
                                                auto results = library.findBooksByAuthor(query);
                                                if (!results.empty()) {
                                                    cout << "\nFound " << results.size() << " book(s):" << endl;
                                                    for (const auto& book : results) {
                                                        book.displayBookDetails();
                                                    }
                                                } else {
                                                    cout << "No books found!" << endl;
                                                }
                                            }
                                            break;
                                    }
                                }
                                break;
                                
                            case 0: // Back to main menu
                                break;
                                
                            default:
                                cout << "Invalid choice!" << endl;
                        }
                        
                        if (adminChoice != 0) {
                            pauseScreen();
                        }
                    } while (adminChoice != 0);
                }
                break;
                
            case 7: // Statistics
                {
                    cout << "\n══════════════════════════════════════" << endl;
                    cout << "           LIBRARY STATISTICS" << endl;
                    cout << "══════════════════════════════════════" << endl;
                    cout << "Total Books: " << library.getBookCount() << endl;
                    cout << "Available Books: " << library.getAvailableCount() << endl;
                    cout << "Borrowed Books: " << library.getBorrowedCount() << endl;
                    cout << "══════════════════════════════════════" << endl;
                }
                pauseScreen();
                break;
                
            case 8: // Test sorting algorithms
                {
                    cout << "\n══════════════════════════════════════" << endl;
                    cout << "     TESTING SORTING ALGORITHMS" << endl;
                    cout << "══════════════════════════════════════" << endl;
                    
                    cout << "\n1. Testing Bubble Sort (by ISBN)..." << endl;
                    library.sortBooksByISBN();
                    library.displayAllBooks();
                    
                    cout << "\n2. Testing Selection Sort (by Title)..." << endl;
                    library.sortBooksByTitle();
                    library.displayAllBooks();
                    
                    cout << "\n3. Testing Insertion Sort (by Author)..." << endl;
                    library.sortBooksByAuthor();
                    library.displayAllBooks();
                }
                pauseScreen();
                break;
                
            case 9: // Test search algorithms
                {
                    cout << "\n══════════════════════════════════════" << endl;
                    cout << "     TESTING SEARCH ALGORITHMS" << endl;
                    cout << "══════════════════════════════════════" << endl;
                    
                    string testISBN = "9780743273565"; // The Great Gatsby
                    
                    cout << "\n1. Linear Search for ISBN: " << testISBN << endl;
                    Book* linearResult = library.linearSearchByISBN(testISBN);
                    if (linearResult != nullptr) {
                        cout << "Found using Linear Search:" << endl;
                        linearResult->displayBookDetails();
                    }
                    
                    cout << "\n2. Binary Search for ISBN: " << testISBN << endl;
                    Book* binaryResult = library.binarySearchByISBN(testISBN);
                    if (binaryResult != nullptr) {
                        cout << "Found using Binary Search:" << endl;
                        binaryResult->displayBookDetails();
                    }
                }
                pauseScreen();
                break;
                
            default:
                cout << "Invalid choice! Please try again." << endl;
                pauseScreen();
        }
        
        clearScreen();
    }
    
    return 0;
}

// Function definitions
void displayMainMenu() {
    cout << "\n══════════════════════════════════════════════════════════" << endl;
    cout << "                      MAIN MENU" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
    cout << "1. Display All Books" << endl;
    cout << "2. Borrow a Book" << endl;
    cout << "3. Return a Book" << endl;
    cout << "4. Display Available Books" << endl;
    cout << "5. Display Borrowed Books" << endl;
    cout << "6. Admin Menu (Add/Remove/Sort/Search)" << endl;
    cout << "7. View Library Statistics" << endl;
    cout << "8. Test Sorting Algorithms" << endl;
    cout << "9. Test Search Algorithms" << endl;
    cout << "0. Exit" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
}

void displayAdminMenu() {
    cout << "\n══════════════════════════════════════════════════════════" << endl;
    cout << "                      ADMIN MENU" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
    cout << "1. Add New Book" << endl;
    cout << "2. Remove a Book" << endl;
    cout << "3. Sort Books" << endl;
    cout << "4. Search Books" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
}

void displaySortingMenu() {
    cout << "\n══════════════════════════════════════" << endl;
    cout << "           SORT BOOKS BY" << endl;
    cout << "══════════════════════════════════════" << endl;
    cout << "1. ISBN (Bubble Sort)" << endl;
    cout << "2. Title (Selection Sort)" << endl;
    cout << "3. Author (Insertion Sort)" << endl;
    cout << "══════════════════════════════════════" << endl;
}

void displaySearchMenu() {
    cout << "\n══════════════════════════════════════" << endl;
    cout << "           SEARCH BOOKS BY" << endl;
    cout << "══════════════════════════════════════" << endl;
    cout << "1. ISBN" << endl;
    cout << "2. Title" << endl;
    cout << "3. Author" << endl;
    cout << "══════════════════════════════════════" << endl;
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}