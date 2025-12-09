#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include <vector>

class Library {
private:
    std::vector<Book> books;
    static const int MAX_BOOKS = 100; // Maximum books library can hold
    
public:
    // Constructor
    Library();
    
    // Book management
    void initializeSampleBooks();
    bool addBook(const Book& book);
    bool removeBook(const std::string& isbn);
    
    // Search operations
    Book* findBookByISBN(const std::string& isbn);
    std::vector<Book> findBooksByTitle(const std::string& title);
    std::vector<Book> findBooksByAuthor(const std::string& author);
    
    // Borrow and return operations
    bool borrowBook(const std::string& isbn);
    bool returnBook(const std::string& isbn);
    
    // Display functions
    void displayAllBooks() const;
    void displayAvailableBooks() const;
    void displayBorrowedBooks() const;
    
    // Sorting functions
    void sortBooksByISBN();
    void sortBooksByTitle();
    void sortBooksByAuthor();
    
    // Utility functions
    int getBookCount() const;
    int getAvailableCount() const;
    int getBorrowedCount() const;
    
    // Sorting algorithms implementation
    void bubbleSortByISBN();
    void selectionSortByTitle();
    void insertionSortByAuthor();
    
    // Search algorithms implementation
    Book* linearSearchByISBN(const std::string& isbn);
    Book* binarySearchByISBN(const std::string& isbn);
    
private:
    // Helper functions for sorting
    void swapBooks(Book& a, Book& b);
};

#endif