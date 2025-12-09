#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
#include <iomanip>

class Book {
private:
    std::string title;
    std::string author;
    std::string isbn;
    bool isAvailable;
    std::string dateAdded;
    
    // Helper function for validation
    static bool isValidISBN(const std::string& isbn);
    static bool isValidDate(const std::string& date);
    
public:
    // Constructors
    Book();
    Book(std::string title, std::string author, std::string isbn, bool available, std::string date);
    
    // Getters
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getISBN() const;
    bool getAvailability() const;
    std::string getDateAdded() const;
    
    // Setters with validation
    void setBookDetails(std::string title, std::string author, std::string isbn, bool available, std::string date);
    void setTitle(std::string title);
    void setAuthor(std::string author);
    void setISBN(std::string isbn);
    void setAvailability(bool available);
    void setDateAdded(std::string date);
    
    // Core functionality
    bool borrowBook();
    bool returnBook();
    void displayBookDetails() const;
    
    // Validation methods
    bool validateBook() const;
    
    // Operator overloading for sorting
    bool operator<(const Book& other) const;
    bool operator==(const Book& other) const;
};

#endif