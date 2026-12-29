// Library Management System
// C++ Project for B.Tech CSE (2nd Year)
// Concepts: OOP (classes, objects, encapsulation), STL vectors,
//           file handling, searching, sorting, menu-driven program
#include <bits/stdc++.h>
using namespace std;

struct Book {
    int id;
    string title, author;
    bool issued = false;
    string issuedTo;
};

vector<Book> books;
const string FILE_NAME = "library_data.txt";

void saveData() {
    ofstream out(FILE_NAME);
    for (auto &b : books)
        out << b.id << "|" << b.title << "|" << b.author << "|"
            << b.issued << "|" << b.issuedTo << "\n";
}

void loadData() {
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line)) {
        stringstream ss(line); string part; Book b;
        getline(ss, part, '|'); b.id = stoi(part);
        getline(ss, b.title, '|');
        getline(ss, b.author, '|');
        getline(ss, part, '|'); b.issued = stoi(part);
        getline(ss, b.issuedTo, '|');
        books.push_back(b);
    }
}

int nextId() {
    int mx = 0;
    for (auto &b : books) mx = max(mx, b.id);
    return mx + 1;
}

void addBook() {
    Book b; b.id = nextId();
    cout << "Enter title: "; cin.ignore(); getline(cin, b.title);
    cout << "Enter author: "; getline(cin, b.author);
    books.push_back(b); saveData();
    cout << "Book added with ID " << b.id << "\n";
}

void displayBooks() {
    if (books.empty()) { cout << "No books in library.\n"; return; }
    cout << "\nID | Title | Author | Status\n";
    for (auto &b : books)
        cout << b.id << " | " << b.title << " | " << b.author << " | "
             << (b.issued ? "Issued to " + b.issuedTo : "Available") << "\n";
}

Book* findBook(int id) {
    for (auto &b : books) if (b.id == id) return &b;
    return nullptr;
}

void searchBook() {
    cout << "Enter keyword: "; string key; cin.ignore(); getline(cin, key);
    transform(key.begin(), key.end(), key.begin(), ::tolower);
    bool found = false;
    for (auto &b : books) {
        string t = b.title, a = b.author;
        transform(t.begin(), t.end(), t.begin(), ::tolower);
        transform(a.begin(), a.end(), a.begin(), ::tolower);
        if (t.find(key) != string::npos || a.find(key) != string::npos) {
            cout << b.id << " | " << b.title << " | " << b.author << "\n";
            found = true;
        }
    }
    if (!found) cout << "No matching book found.\n";
}

void issueBook() {
    int id; cout << "Enter book ID: "; cin >> id;
    Book* b = findBook(id);
    if (!b) { cout << "Book not found.\n"; return; }
    if (b->issued) { cout << "Already issued to " << b->issuedTo << "\n"; return; }
    cout << "Enter student name: "; cin.ignore(); getline(cin, b->issuedTo);
    b->issued = true; saveData();
    cout << "Issued successfully.\n";
}

void returnBook() {
    int id; cout << "Enter book ID: "; cin >> id;
    Book* b = findBook(id);
    if (!b) { cout << "Book not found.\n"; return; }
    if (!b->issued) { cout << "Book is not issued.\n"; return; }
    b->issued = false; b->issuedTo = ""; saveData();
    cout << "Returned successfully.\n";
}

void deleteBook() {
    int id; cout << "Enter book ID: "; cin >> id;
    auto it = remove_if(books.begin(), books.end(),
                        [&](Book &b){ return b.id == id; });
    if (it == books.end()) { cout << "Book not found.\n"; return; }
    books.erase(it, books.end()); saveData();
    cout << "Book deleted.\n";
}

void sortBooks() {
    sort(books.begin(), books.end(),
         [](const Book& a, const Book& b){ return a.title < b.title; });
    displayBooks();
}

int main() {
    loadData();
    int choice;
    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n"
             << "1. Add Book\n2. Display All Books\n3. Search Book\n"
             << "4. Issue Book\n5. Return Book\n6. Delete Book\n"
             << "7. Sort Books by Title\n8. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: deleteBook(); break;
            case 7: sortBooks(); break;
            case 8: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 8);
    return 0;
}
