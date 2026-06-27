#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Book
{
public:
    string title;
    string author;
    string shelf;
    int year;
};

Book books[100];
int n = 0;
void addBook()
{
    cout << "\nEnter Book Title: ";
    cin.ignore();
    getline(cin, books[n].title);

    cout << "Enter Author Name: ";
    getline(cin, books[n].author);

    cout << "Enter Shelf Number: ";
    getline(cin, books[n].shelf);

    cout << "Enter Publishing Year: ";
    cin >> books[n].year;

    n++;

    cout << "\nBook Added Successfully!\n";
}
void displayBooks()
{
    if (n == 0)
    {
        cout << "\nNo Books Available!\n";
        return;
    }

    cout << "\n========== Book List ==========\n";

    for (int i = 0; i < n; i++)
    {
        cout << "\nBook " << i + 1 << endl;
        cout << "Title : " << books[i].title << endl;
        cout << "Author : " << books[i].author << endl;
        cout << "Shelf : " << books[i].shelf << endl;
        cout << "Year : " << books[i].year << endl;
    }
}
void searchBook()
{
    string searchTitle;

    cout << "\nEnter Book Title to Search: ";
    cin.ignore();
    getline(cin, searchTitle);

    for (int i = 0; i < n; i++)
    {
        if (books[i].title == searchTitle)
        {
            cout << "\nBook Found!\n";
            cout << "Title : " << books[i].title << endl;
            cout << "Author : " << books[i].author << endl;
            cout << "Shelf : " << books[i].shelf << endl;
            cout << "Year : " << books[i].year << endl;
            return;
        }
    }

    cout << "\nBook Not Found!\n";
}
void updateBook()
{
    string searchTitle;

    cout << "\nEnter Book Title to Update: ";
    cin.ignore();
    getline(cin, searchTitle);

    for (int i = 0; i < n; i++)
    {
        if (books[i].title == searchTitle)
        {
            cout << "\nEnter New Title: ";
            getline(cin, books[i].title);

            cout << "Enter New Author: ";
            getline(cin, books[i].author);

            cout << "Enter New Shelf: ";
            getline(cin, books[i].shelf);

            cout << "Enter New Publishing Year: ";
            cin >> books[i].year;

            cout << "\nBook Updated Successfully!\n";
            return;
        }
    }

    cout << "\nBook Not Found!\n";
}
void deleteBook()
{
    string searchTitle;

    cout << "\nEnter Book Title to Delete: ";
    cin.ignore();
    getline(cin, searchTitle);

    for (int i = 0; i < n; i++)
    {
        if (books[i].title == searchTitle)
        {
            for (int j = i; j < n - 1; j++)
            {
                books[j] = books[j + 1];
            }

            n--;

            cout << "\nBook Deleted Successfully!\n";
            return;
        }
    }

    cout << "\nBook Not Found!\n";
}
void saveToFile()
{
    ofstream file("books.txt");

    for (int i = 0; i < n; i++)
    {
        file << books[i].title << endl;
        file << books[i].author << endl;
        file << books[i].shelf << endl;
        file << books[i].year << endl;
    }

    file.close();
}
void loadFromFile()
{
    ifstream file("books.txt");

    if (!file)
        return;

    while (getline(file, books[n].title))
    {
        getline(file, books[n].author);
        getline(file, books[n].shelf);
        file >> books[n].year;
        file.ignore();

        n++;
    }

    file.close();
}
void menu()
{
    cout << "\n========== Library Management System ==========\n";
    cout << "1. Add Book\n";
    cout << "2. Display All Books\n";
    cout << "3. Search Book\n";
    cout << "4. Update Book\n";
    cout << "5. Delete Book\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}
int main()
{
    loadFromFile();

    int choice;

    do
    {
        menu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            addBook();
            saveToFile();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            updateBook();
            saveToFile();
            break;

        case 5:
            deleteBook();
            saveToFile();
            break;

        case 6:
            saveToFile();
            cout << "\nThank You for Using Library Management System!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
