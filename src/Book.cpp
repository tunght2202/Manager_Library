#include "Book.h"
#include <regex>
#include <stdexcept>

using namespace std;

// Default constructor
Book::Book() : title(""), author(""), isbn(""), isAvailable(true), dateAdded("") {}

// Parameterized constructor
Book::Book(string title, string author, string isbn, bool available, string date) {
    setBookDetails(title, author, isbn, available, date);
}

// Validation helper functions
bool Book::isValidISBN(const string& isbn) {
    // Simple validation: 10 or 13 digits, optional hyphens
    regex pattern("^(?:\\d{10}|\\d{13}|\\d{3}-\\d{10}|\\d{3}-\\d{10}-\\d{1})$");
    return regex_match(isbn, pattern);
}

bool Book::isValidDate(const string& date) {
    // Validate YYYY-MM-DD format
    regex pattern("^\\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12][0-9]|3[01])$");
    if (!regex_match(date, pattern)) return false;
    
    // Basic date validation
    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    
    if (year < 2000 || year > 2024) return false;
    if (month < 1 || month > 12) return false;
    
    // Check days in month
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (day < 1 || day > daysInMonth[month - 1]) return false;
    
    return true;
}

// Getters
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getISBN() const { return isbn; }
bool Book::getAvailability() const { return isAvailable; }
string Book::getDateAdded() const { return dateAdded; }

// Setters with validation
void Book::setBookDetails(string title, string author, string isbn, bool available, string date) {
    setTitle(title);
    setAuthor(author);
    setISBN(isbn);
    setAvailability(available);
    setDateAdded(date);
}

void Book::setTitle(string title) {
    if (title.empty()) {
        throw invalid_argument("Title cannot be empty");
    }
    this->title = title;
}

void Book::setAuthor(string author) {
    if (author.empty()) {
        throw invalid_argument("Author cannot be empty");
    }
    this->author = author;
}

void Book::setISBN(string isbn) {
    if (!isValidISBN(isbn)) {
        throw invalid_argument("Invalid ISBN format. Use 10 or 13 digits.");
    }
    this->isbn = isbn;
}

void Book::setAvailability(bool available) {
    this->isAvailable = available;
}

void Book::setDateAdded(string date) {
    if (!isValidDate(date)) {
        throw invalid_argument("Invalid date format. Use YYYY-MM-DD");
    }
    this->dateAdded = date;
}

// Core functionality
bool Book::borrowBook() {
    if (isAvailable) {
        isAvailable = false;
        return true; // Successfully borrowed
    }
    return false; // Already borrowed
}

bool Book::returnBook() {
    if (!isAvailable) {
        isAvailable = true;
        return true; // Successfully returned
    }
    return false; // Was already available
}

void Book::displayBookDetails() const {
    cout << "\n========================================" << endl;
    cout << "TITLE: " << title << endl;
    cout << "AUTHOR: " << author << endl;
    cout << "ISBN: " << isbn << endl;
    cout << "STATUS: " << (isAvailable ? "AVAILABLE" : "BORROWED") << endl;
    cout << "DATE ADDED: " << dateAdded << endl;
    cout << "========================================\n" << endl;
}

// Validation method
bool Book::validateBook() const {
    return !title.empty() && !author.empty() && isValidISBN(isbn) && isValidDate(dateAdded);
}

// Operator overloading for sorting
bool Book::operator<(const Book& other) const {
    return this->isbn < other.isbn;
}

bool Book::operator==(const Book& other) const {
    return this->isbn == other.isbn;
}