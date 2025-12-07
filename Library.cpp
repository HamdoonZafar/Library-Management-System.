#include<iostream>
using namespace std;
#include"Library.h"

Author::Author (string name) : name(name) {}
Publisher::Publisher (string name) : name(name) {}

Book::Book(string id, string title, Author author, Publisher publisher) :
    id(id), title(title), author(author), publisher(publisher), isIssued(false) {}

string Book::getId() const {
    return id;
}
string Book::getTitle() const {
    return title;
}
Author Book::getAuthor() const {
    return author;
}
bool Book::getIssuedStatus() const {
    return isIssued;
}
void Book::setIssuedStatus(bool status) {
    isIssued = status;
}

User::User(string id, string name) : id(id), name(name) {}

Admin::Admin() : User("admin", "Administrator") {}

void Admin::displayMenu() {
    cout << "\n--- Admin Menu ---\n";
}

void Admin::addBook(map<string, Book>& books) {
    string id, title, authorName, publisherName;
    cout << "Enter Book ID: "; cin >> id;
    cout << "Enter Title: "; cin.ignore(); getline(cin, title);
    cout << "Enter Author: "; getline(cin, authorName);
    cout << "Enter Publisher: "; getline(cin, publisherName);
    books[id] = Book(id, title, Author(authorName), Publisher(publisherName));
    cout << "Book added.\n";
}

void Admin::removeBook(map<string, Book>& books) {
    string id;
    cout << "Enter Book ID to remove: "; cin >> id;
    if (books.erase(id)) cout << "Book removed.\n";
    else cout << "Book not found.\n";
}

Student::Student(string id, string name) : User(id, name) {}

void Student::displayMenu() {
    cout << "\n--- Student Menu ---\n";
}

void Student::borrowBook(map<string, Book>& books) {
    string id;
    Student::displayAllBooks(books);
    cout << endl;
    cout << "Enter Book ID to borrow: "; cin >> id;
    if (books.count(id) && !books[id].getIssuedStatus()) {
        books[id].setIssuedStatus(true);
        borrowedBooks[id] = books[id];
        cout << "Book borrowed.\n";
    } else {
        cout << "Book not available.\n";
    }
}

void Student::returnBook(map<string, Book>& books) {
    string id;
    cout << "Enter Book ID to return: "; cin >> id;
    if (borrowedBooks.count(id)) {
        books[id].setIssuedStatus(false);
        borrowedBooks.erase(id);
        cout << "Book returned.\n";
    } else {
        cout << "Book not borrowed.\n";
    }
}

map<string, Book> Student::getBorrowedBooks() {
    return borrowedBooks;
}

void FileManager::saveBooks(const map<string, Book>& books) {
    json j;
    for (const auto& [id, book] : books) {
        j[id] = {
            {"title", book.getTitle()},
            {"author", book.getAuthor().name},
            {"issued", book.getIssuedStatus()}
        };
    }
    ofstream file("books.json");
    file << j.dump(4);
}

void FileManager::loadBooks(map<string, Book>& books) {
    ifstream file("books.json");

    if (!file.good()) {
        cout << "books.json missing or unreadable. Skipping load.\n";
        return;
    }

    json j;
    file >> j;

    if (j.empty()) {
        cout << "books.json is empty or has no data. No books loaded.\n";
        return;
    }

    for (auto& [id, data] : j.items()) {
        books[id] = Book(id, data["title"], Author(data["author"]), Publisher(""));
        books[id].setIssuedStatus(data["issued"]);
    }
}

LibrarySystem* LibrarySystem::instance = nullptr;

LibrarySystem::LibrarySystem() {
    loadData();
}

LibrarySystem* LibrarySystem::getInstance() {
    if (!instance) instance = new LibrarySystem();
    return instance;
}

void LibrarySystem::loadData() {
    FileManager::loadBooks(books);
}

void LibrarySystem::saveData() {
    FileManager::saveBooks(books);
}

void LibrarySystem::adminMenu() {
    admin.displayMenu();
    int choice;
    do {
        cout << "1. Add Book\n2. Remove Book\n3. Display Books\n4. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: admin.addBook(books); break;
            case 2: admin.removeBook(books); break;
            case 3: admin.displayAllBooks(books); break;
            case 4: break;
        }
    } while (choice != 4);
    saveData();
}

void LibrarySystem::studentMenu(const string& studentID) {
    if (students.count(studentID) == 0) {
        string name;
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, name );
        students[studentID] = new Student(studentID, name);
    }
    Student* student = students[studentID];
    student->displayMenu();

    int choice;
    do {
        cout << "1. Borrow Book\n2. Return Book\n3. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: student->borrowBook(books); break;
            case 2: student->returnBook(books); break;
        }
    } while (choice != 3);
    saveData();
}

void LibrarySystem::mainMenu() {
    int userType;
    do {
        cout << "\n--- Main Menu ---\n1. Admin\n2. Student\n3. Exit\nChoice: ";
        cin >> userType;
        if (userType == 1) adminMenu();
        else if (userType == 2) {
            string sid;
            cout << "Enter Student ID: "; cin >> sid;
            studentMenu(sid);
        }
    } while (userType != 3);
}

void Admin::displayAllBooks(const map<string, Book>& books) {
    cout << "\n--- All Books ---\n";
    for (const auto& [id, book] : books) {
        cout << "ID: " << book.getId()
             << ", Title: " << book.getTitle()
             << ", Author: " << book.getAuthor().name
             << ", Issued: " << (book.getIssuedStatus() ? "Yes" : "No") << endl;
    }
}

void Student::displayAllBooks(const map<string, Book>& books) {
    cout << "\n--- Available Books ---\n";
    for (const auto& [id, book] : books) {
        cout << "ID: " << book.getId()
             << ", Title: " << book.getTitle()
             << ", Author: " << book.getAuthor().name
             << ", Issued: " << (book.getIssuedStatus() ? "Yes" : "No") << endl;
    }
}

void Student::searchBookByAuthor(const map<string, Book>& books) {
    string authorName;
    cout << "Enter Author Name to Search: ";
    cin.ignore();
    getline(cin, authorName);
    bool found = false;
    for (const auto& [id, book] : books) {
        if (book.getAuthor().name == authorName) {
            cout << "ID: " << book.getId()
                 << ", Title: " << book.getTitle()
                 << ", Issued: " << (book.getIssuedStatus() ? "Yes" : "No") << endl;
            found = true;
        }
    }
    if (!found) cout << "No books found by author: " << authorName<<endl;
}
void Student::searchBookByTitle(const map<string, Book>& books) {
    string title;
    cout << "Enter Title to Search: ";
    cin.ignore();
    getline(cin, title);
    bool found = false;
    for (const auto& [id, book] : books) {
        if (book.getTitle() == title) {
            cout << "ID: " << book.getId();
            cout << ", Title: " << book.getTitle();
            cout << ", Author: " << book.getAuthor().name
                 << ", Issued: " << (book.getIssuedStatus() ? "Yes" : "No") << endl;
            found = true;
        }
    }
    if (!found) cout << "No books found with title: " << title << endl;
}