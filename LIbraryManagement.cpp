#include <iostream>   // Para sa input and output, like cout and cin
#include <fstream>    // for file handling
#include <cstring>    // Para sa string functions, pero dito manual copy tayo

using namespace std; // Para di na tayo mag std:: lagi

// ================= BOOK CLASS =================
class Book {
private:
    char title[1000];   // for title
    char author[1000];  // for author ma'am
    char isbn[100];    // isbn 
    bool available;   // Kung available pa o naagaw na :((

   
    void copyString(char* dest, const char* src, int maxLength) {
        int i = 0;
        while (src[i] != '\0' && i < maxLength - 1) { // loop bawat character
            dest[i] = src[i]; // copy bawat character
            i++;
        }
        dest[i] = '\0'; // lagay null terminator
    }

public:
    
    Book() {
        title[0] = '\0';
        author[0] = '\0';
        isbn[0] = '\0';
        available = true; //  available yung book unless kunin
    }

  
    void setBook(const char* t, const char* a, const char* i) {
        copyString(title, t, sizeof(title));   // title
        copyString(author, a, sizeof(author)); // author
        copyString(isbn, i, sizeof(isbn));     // ISBN
        available = true; // kapag bagong book tas di hiniram matik true = available
    }

    // Display 
    void displayBook() {
        cout << "Title: " << title 
             << ", Author: " << author 
             << ", ISBN: " << isbn 
             << ", " << (available ? "Available" : "Borrowed") << endl;
    }

    // Getter 
    const char* getISBN() { return isbn; }  
    bool isAvailable() { return available; } 

    // para makita kung borrowed or not
    void setAvailability(bool avail) { available = avail; }

    // Save book 
    void save(ofstream& out) {
        out << title << ";" << author << ";" << isbn << ";" << available << endl;
    }

    // Load book from file
    void load(const char* line) {
        char temp[200];  
        copyString(temp, line, sizeof(temp)); // copy para safe yung parsing

        char* token = strtok(temp, ";");  
        if (token) copyString(title, token, sizeof(title));  

        token = strtok(NULL, ";");  
        if (token) copyString(author, token, sizeof(author));  

        token = strtok(NULL, ";");  
        if (token) copyString(isbn, token, sizeof(isbn));  

        token = strtok(NULL, ";");  
        if (token) available = (token[0] == '1'); // manual check kung 1 or 0
    }
};

class User {
private:
    char name[50];  // Name ng user
    char id[20];    // ID ng user

    void copyString(char* dest, const char* src, int maxLength) {
        int i = 0;
        while (src[i] != '\0' && i < maxLength - 1) {
            dest[i] = src[i];
            i++;
        }
        dest[i] = '\0';
    }

public:
    User() {
        name[0] = '\0';
        id[0] = '\0';
    }

    void setUser(const char* n, const char* i) {
        copyString(name, n, sizeof(name));
        copyString(id, i, sizeof(id));
    }

    void displayUser() {
        cout << "Name: " << name << ", ID: " << id << endl;
    }

    const char* getID() { return id; }

    void save(ofstream& out) {
        out << name << ";" << id << endl;
    }

    void load(const char* line) {
        char temp[100];
        copyString(temp, line, sizeof(temp));

        char* token = strtok(temp, ";");
        if (token) copyString(name, token, sizeof(name));

        token = strtok(NULL, ";");
        if (token) copyString(id, token, sizeof(id));
    }
};


class Library {
private:
    Book books[100];  // max 
    User users[100];  // max 
    int bookCount;    // ilan na books
    int userCount;    // ilan na users

public:
    Library() {
        bookCount = 0;
        userCount = 0;
    }

    // Add 
    void addBook(const char* t, const char* a, const char* i) {
        books[bookCount].setBook(t, a, i);
        bookCount++;
    }

    // Register
    void registerUser(const char* n, const char* i) {
        users[userCount].setUser(n, i);
        userCount++;
    }

    // Display
    void displayBooks() {
        for (int i = 0; i < bookCount; i++) {
            books[i].displayBook();
        }
    }

    // Display 
    void displayUsers() {
        for (int i = 0; i < userCount; i++) {
            users[i].displayUser();
        }
    }

    // Borrow 
    void borrowBook(const char* isbn, const char* userId) {
        bool foundBook = false, foundUser = false;
        for (int i = 0; i < bookCount; i++) {
            if (strcmp(books[i].getISBN(), isbn) == 0) {
                foundBook = true;
                if (books[i].isAvailable()) {
                    for (int j = 0; j < userCount; j++) {
                        if (strcmp(users[j].getID(), userId) == 0) {
                            foundUser = true;
                            books[i].setAvailability(false);
                            cout << "Book borrowed successfully!\n";
                        }
                    }
                }
            }
        }
        if (!foundBook) cout << "Book not found!\n";
        if (!foundUser) cout << "User not found!\n";
    }

    // Return 
    void returnBook(const char* isbn) {
        bool found = false;
        for (int i = 0; i < bookCount; i++) {
            if (strcmp(books[i].getISBN(), isbn) == 0) {
                found = true;
                books[i].setAvailability(true);
                cout << "Book returned successfully!\n";
            }
        }
        if (!found) cout << "Book not found!\n";
    }
};


int main() {
    Library library; 
    int choice;    
    char title[50], author[50], isbn[20], name[50], id[20];

    while (true) {
     
        cout << "\n--- Library Menu ---\n";
        cout << "1. Add Book\n2. Register User\n3. Display Books\n4. Display Users\n";
        cout << "5. Borrow Book\n6. Return Book\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter title: "; cin >> title;
            cout << "Enter author: "; cin >> author;
            cout << "Enter ISBN: "; cin >> isbn;
            library.addBook(title, author, isbn);
        }
        else if (choice == 2) {
            cout << "Enter name: "; cin >> name;
            cout << "Enter ID: "; cin >> id;
            library.registerUser(name, id);
        }
        else if (choice == 3) {
            library.displayBooks();
        }
        else if (choice == 4) {
            library.displayUsers();
        }
        else if (choice == 5) {
            cout << "Enter ISBN: "; cin >> isbn;
            cout << "Enter User ID: "; cin >> id;
            library.borrowBook(isbn, id);
        }
        else if (choice == 6) {
            cout << "Enter ISBN: "; cin >> isbn;
            library.returnBook(isbn);
        }
        else if (choice == 7) {
            break; // exit na 
        }
        else {
            cout << "Invalid choice! Try again.\n"; // iba pinili
        }
    }
    return 0;
}

