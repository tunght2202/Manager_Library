#include "Library.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

using namespace std;

// Constructor
Library::Library() {
    books.reserve(MAX_BOOKS);
}

// Initialize with sample books
void Library::initializeSampleBooks() {
    try {
        books.clear();
        
        // Sample books
        books.push_back(Book("The Great Gatsby", "F. Scott Fitzgerald", 
                           "9780743273565", true, "2023-01-15"));
        books.push_back(Book("1984", "George Orwell", 
                           "9780451524935", true, "2023-02-20"));
        books.push_back(Book("To Kill a Mockingbird", "Harper Lee", 
                           "9780446310789", false, "2023-03-10"));
        books.push_back(Book("The Catcher in the Rye", "J.D. Salinger", 
                           "9780316769488", true, "2023-04-05"));
        books.push_back(Book("Pride and Prejudice", "Jane Austen", 
                           "9780141439518", true, "2023-05-12"));
        
        cout << "✓ Sample books initialized successfully!\n" << endl;
    }
    catch (const exception& e) {
        cerr << "Error initializing books: " << e.what() << endl;
    }
}

// Add a new book
bool Library::addBook(const Book& book) {
    if (books.size() >= MAX_BOOKS) {
        cout << "Library is full! Cannot add more books." << endl;
        return false;
    }
    
    // Check if ISBN already exists
    for (const auto& b : books) {
        if (b.getISBN() == book.getISBN()) {
            cout << "Book with ISBN " << book.getISBN() << " already exists!" << endl;
            return false;
        }
    }
    
    books.push_back(book);
    cout << "✓ Book added successfully!" << endl;
    return true;
}

// Remove a book by ISBN
bool Library::removeBook(const string& isbn) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getISBN() == isbn) {
            books.erase(it);
            cout << "✓ Book removed successfully!" << endl;
            return true;
        }
    }
    cout << "✗ Book with ISBN " << isbn << " not found!" << endl;
    return false;
}

// Find book by ISBN (returns pointer)
Book* Library::findBookByISBN(const string& isbn) {
    for (auto& book : books) {
        if (book.getISBN() == isbn) {
            return &book;
        }
    }
    return nullptr;
}

// Find books by title
vector<Book> Library::findBooksByTitle(const string& title) {
    vector<Book> results;
    for (const auto& book : books) {
        if (book.getTitle().find(title) != string::npos) {
            results.push_back(book);
        }
    }
    return results;
}

// Find books by author
vector<Book> Library::findBooksByAuthor(const string& author) {
    vector<Book> results;
    for (const auto& book : books) {
        if (book.getAuthor().find(author) != string::npos) {
            results.push_back(book);
        }
    }
    return results;
}

// Borrow a book
bool Library::borrowBook(const string& isbn) {
    Book* book = findBookByISBN(isbn);
    if (book == nullptr) {
        cout << "✗ Book with ISBN " << isbn << " not found!" << endl;
        return false;
    }
    
    if (book->borrowBook()) {
        cout << "✓ Book borrowed successfully!" << endl;
        return true;
    } else {
        cout << "✗ Book is already borrowed!" << endl;
        return false;
    }
}

// Return a book
bool Library::returnBook(const string& isbn) {
    Book* book = findBookByISBN(isbn);
    if (book == nullptr) {
        cout << "✗ Book with ISBN " << isbn << " not found!" << endl;
        return false;
    }
    
    if (book->returnBook()) {
        cout << "✓ Book returned successfully!" << endl;
        return true;
    } else {
        cout << "✗ Book was already available!" << endl;
        return false;
    }
}

// Display all books
void Library::displayAllBooks() const {
    if (books.empty()) {
        cout << "No books in the library!" << endl;
        return;
    }
    
    cout << "\n══════════════════════════════════════════════════════════════════════" << endl;
    cout << "                          ALL BOOKS IN LIBRARY" << endl;
    cout << "══════════════════════════════════════════════════════════════════════" << endl;
    
    cout << left << setw(5) << "No." 
         << setw(25) << "Title" 
         << setw(20) << "Author" 
         << setw(15) << "ISBN" 
         << setw(12) << "Status" 
         << setw(12) << "Date Added" << endl;
    cout << string(95, '-') << endl;
    
    for (size_t i = 0; i < books.size(); i++) {
        const Book& book = books[i];
        cout << left << setw(5) << i + 1
             << setw(25) << (book.getTitle().length() > 23 ? 
                           book.getTitle().substr(0, 23) + ".." : book.getTitle())
             << setw(20) << (book.getAuthor().length() > 18 ? 
                           book.getAuthor().substr(0, 18) + ".." : book.getAuthor())
             << setw(15) << book.getISBN()
             << setw(12) << (book.getAvailability() ? "Available" : "Borrowed")
             << setw(12) << book.getDateAdded() << endl;
    }
    cout << "══════════════════════════════════════════════════════════════════════\n" << endl;
}

// Display available books
void Library::displayAvailableBooks() const {
    cout << "\n══════════════════════════════════════════════════════════" << endl;
    cout << "                  AVAILABLE BOOKS" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
    
    bool found = false;
    for (const auto& book : books) {
        if (book.getAvailability()) {
            book.displayBookDetails();
            found = true;
        }
    }
    
    if (!found) {
        cout << "No available books at the moment." << endl;
    }
}

// Display borrowed books
void Library::displayBorrowedBooks() const {
    cout << "\n══════════════════════════════════════════════════════════" << endl;
    cout << "                  BORROWED BOOKS" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
    
    bool found = false;
    for (const auto& book : books) {
        if (!book.getAvailability()) {
            book.displayBookDetails();
            found = true;
        }
    }
    
    if (!found) {
        cout << "No borrowed books at the moment." << endl;
    }
}

// Sorting functions
void Library::sortBooksByISBN() {
    bubbleSortByISBN();
    cout << "✓ Books sorted by ISBN (using Bubble Sort)" << endl;
}

void Library::sortBooksByTitle() {
    selectionSortByTitle();
    cout << "✓ Books sorted by Title (using Selection Sort)" << endl;
}

void Library::sortBooksByAuthor() {
    insertionSortByAuthor();
    cout << "✓ Books sorted by Author (using Insertion Sort)" << endl;
}

// Utility functions
int Library::getBookCount() const { return books.size(); }
int Library::getAvailableCount() const {
    int count = 0;
    for (const auto& book : books) {
        if (book.getAvailability()) count++;
    }
    return count;
}
int Library::getBorrowedCount() const {
    int count = 0;
    for (const auto& book : books) {
        if (!book.getAvailability()) count++;
    }
    return count;
}

// Helper function
void Library::swapBooks(Book& a, Book& b) {
    Book temp = a;
    a = b;
    b = temp;
}

// Sorting Algorithms Implementation
void Library::bubbleSortByISBN() {
    int n = books.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (books[j + 1] < books[j]) {
                swapBooks(books[j], books[j + 1]);
            }
        }
    }
}

void Library::selectionSortByTitle() {
    int n = books.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (books[j].getTitle() < books[minIdx].getTitle()) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapBooks(books[i], books[minIdx]);
        }
    }
}

void Library::insertionSortByAuthor() {
    int n = books.size();
    for (int i = 1; i < n; i++) {
        Book key = books[i];
        int j = i - 1;
        
        while (j >= 0 && books[j].getAuthor() > key.getAuthor()) {
            books[j + 1] = books[j];
            j--;
        }
        books[j + 1] = key;
    }
}

// Search Algorithms Implementation
Book* Library::linearSearchByISBN(const string& isbn) {
    for (auto& book : books) {
        if (book.getISBN() == isbn) {
            return &book;
        }
    }
    return nullptr;
}

Book* Library::binarySearchByISBN(const string& isbn) {
    // First, sort the books by ISBN
    sortBooksByISBN();
    
    int left = 0;
    int right = books.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (books[mid].getISBN() == isbn) {
            return &books[mid];
        }
        
        if (books[mid].getISBN() < isbn) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return nullptr;
}