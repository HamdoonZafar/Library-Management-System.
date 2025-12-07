
#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <iostream>
#include <vector>
#include<fstream>
#include <map>
#include <string>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

class Author {
public:
    string name;
    Author(string name = "");
};

class Publisher {
public:
    string name;
    Publisher(string name = "");
};

class Book {
private:
    string id;
    string title;
    Author author;
    Publisher publisher;
    bool isIssued;

public:
    Book(string id = "", string title = "", Author author = Author(), Publisher publisher = Publisher());
    string getId() const;
    string getTitle() const;
    Author getAuthor() const;
    bool getIssuedStatus() const;
    void setIssuedStatus(bool status);
};

class User {
protected:
    string id;
    string name;

public:
    User(string id = "", string name = "");
    virtual void displayMenu() = 0;
};

class Admin : public User {
public:
    Admin();
    void displayMenu();
    void addBook(map<string, Book>& books);
    void removeBook(map<string, Book>& books);
    void displayAllBooks(const map<string, Book>& books);
};

class Student : public User {
private:
    map<string, Book> borrowedBooks;

public:
    Student(string id = "", string name = "");
    void displayMenu();
    void borrowBook(map<string, Book>& books);
    void returnBook(map<string, Book>& books);
    map<string, Book> getBorrowedBooks();
    void displayAllBooks(const map<string, Book>& books);
    void searchBookByAuthor(const map<string, Book>& books);
    void searchBookByTitle(const map<string, Book>& books);
};

class LibrarySystem {
private:
    static LibrarySystem* instance;
    LibrarySystem();
    map<string, Book> books;
    map<string, Student*> students;
    Admin admin;

public:
    static LibrarySystem* getInstance();
    void loadData();
    void saveData();
    void adminMenu();
    void studentMenu(const string& studentID);
    void mainMenu();
};

class FileManager {
public:
    static void saveBooks(const map<string, Book>& books);
    static void loadBooks(map<string, Book>& books);
};
#endif //FUNCTIONS_H
