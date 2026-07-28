#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <limits>
#include <iomanip>

using namespace std;

#include "Book.h"
#include "Student.h"

// Function Declarations
void studentMenu();
void addStudent();
void viewStudents();
void searchStudent();
void deleteStudent();
void addBook();
void viewBooks();
void searchBookByID();
void searchByName();
void issueBook();
void returnBook();
void deleteBook();
void updateBook();
bool login();
void dashboard();
void searchBookByName();
void searchBookByAuthor();
void viewIssuedBooks();
int calculateDays(string issueDate, string returnDate);
void saveTransaction(string date,
                     string type,
                     int bookID,
                     string title,
                     string student,
                     int fine);

bool inputInteger(int &value);
void viewTransactionHistory();
void aboutProject();
bool getStudentName(int id, string &name);

int main()
{
    if(!login())
    {
        return 0;
    }
    dashboard();
    
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "      LIBRARY MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";

        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Search BookByID\n";
        cout << "4. Search BookByName\n";
        cout << "5. Search Book By Author\n";
        cout << "6. View Issued Books\n";
        cout << "7. Issue Book\n";
        cout << "8. Return Book\n";
        cout << "9. Update Book\n";
        cout << "10. Delete Book\n";
        cout << "11. Student Management\n";
        cout << "12. Transaction History\n";
        cout << "13. About Project\n";
        cout << "14. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                viewBooks();
                break;

            case 3:
                searchBookByID();
                break;
            case 4:
                searchBookByName();
                break;

            case 5:
                searchBookByAuthor();
                break;

            case 6:
                viewIssuedBooks();
                break; 

            case 7:
                issueBook();
                break;

            case 8:
                returnBook();
                break;

            case 9:
                 updateBook();
                 break;

            case 10:
                 deleteBook();
                 break;

            case 11:
                 studentMenu();
                 break;
                 
            case 12:
                 viewTransactionHistory();
                 break;     

            case 13:
                 aboutProject();
                 break;
                 
            case 14:
                  cout << "\n=============================================\n";
                  cout << "     THANK YOU FOR USING\n";
                  cout << "   LIBRARY MANAGEMENT SYSTEM\n";
                  cout << "=============================================\n";
                  cout << "Developed By : Gautam Anand\n";
                  cout << "Have a Nice Day!\n";
                  cout << "=============================================\n";
                  break;     

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 14);

    return 0;
}
bool login()
{
    string username, password;

    cout << "=====================================\n";
    cout << "      LIBRARY MANAGEMENT SYSTEM\n";
    cout << "=====================================\n\n";

    cout << "Username : ";
    cin >> username;

    cout << "Password : ";
    cin >> password;

    if(username == "admin" && password == "12345")
    {
        cout << "\nLogin Successful!\n";
        return true;
    }
    else
    {
        cout << "\nInvalid Username or Password!\n";
        return false;
    }
}

// Function Definitions

void addBook()
{
    Book b;

    cout << "\nEnter Book ID : ";
    cin >> b.bookID;

    // Duplicate ID Check
    ifstream checkFile("books.txt");
    Book temp;

    while(checkFile >> temp.bookID)
    {
        checkFile.ignore();

        getline(checkFile, temp.title, '|');
        getline(checkFile, temp.author, '|');
        checkFile >> temp.issued;
        checkFile.ignore();

        if(temp.bookID == b.bookID)
        {
            cout << "\nBook ID Already Exists!\n";
            checkFile.close();
            return;
        }
    }

    checkFile.close();

    cin.ignore();

    cout << "Enter Book Name : ";
    getline(cin, b.title);

    cout << "Enter Author Name : ";
    getline(cin, b.author);

    b.issued = false;
    b.issuedTo = "-";
    b.issueDate = "-";

    ofstream file("books.txt", ios::app);

    if(file.is_open())
    {
       file << b.bookID << "|"
            << b.title << "|"
            << b.author << "|"
            << b.issued << "|"
            << b.issuedTo << "|"
            << b.issueDate << endl;

        file.close();

        cout << "\nBook Added Successfully.\n";
    }
    else
    {
        cout << "\nUnable to Open File.\n";
    }
}

void viewBooks()
{
    ifstream file("books.txt");

    if(!file)
    {
        cout << "\nNo Books Found.\n";
        return;
    }

    Book b;

    cout << "\n=================================================================================\n";
    cout << left
         << setw(8)  << "ID"
         << setw(28) << "Title"
         << setw(20) << "Author"
         << setw(12) << "Status"
         << setw(22) << "Issued To"
         << setw(15) << "Issue Date"
         << endl;
    cout << "=================================================================================\n";

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        cout << left
             << setw(8)  << b.bookID
             << setw(28) << b.title
             << setw(20) << b.author
             << setw(12) << (b.issued ? "Issued" : "Available")
             << setw(22) << b.issuedTo
             << setw(15) << b.issueDate
             << endl;
    }

    cout << "=================================================================================\n";

    file.close();
}

void searchBookByID()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Search: ";
   if(!inputInteger(id))
    return;

    ifstream file("books.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

       getline(file, b.title, '|');
       getline(file, b.author, '|');

       file >> b.issued;
       file.ignore();

       getline(file, b.issuedTo, '|');
       getline(file, b.issueDate);

        if(b.bookID == id)
        {
            cout << "\n========== Book Found ==========\n";
            cout << "Book ID : " << b.bookID << endl;
            cout << "Title   : " << b.title << endl;
            cout << "Author  : " << b.author << endl;
            cout << "Status  : " << (b.issued ? "Issued" : "Available") << endl;
            cout << "Issued To : " << b.issuedTo << endl;
            cout << "Issue Date: " << b.issueDate << endl;

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nBook Not Found.\n";
    }
}
void searchBookByName()
{
    string name;
    bool found = false;

    cin.ignore();

    cout << "\nEnter Book Name : ";
    getline(cin, name);

    ifstream file("books.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        if(b.title == name)
        {
            cout << "\n========== Book Found ==========\n";
            cout << "Book ID : " << b.bookID << endl;
            cout << "Title   : " << b.title << endl;
            cout << "Author  : " << b.author << endl;
            cout << "Status  : " << (b.issued ? "Issued" : "Available") << endl;
            cout << "Issued To : " << b.issuedTo << endl;
            cout << "Issue Date: " << b.issueDate << endl;

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nBook Not Found.\n";
    }
}

void searchBookByAuthor()
{
    string authorName;
    bool found = false;

    cin.ignore();

    cout << "\nEnter Author Name : ";
    getline(cin, authorName);

    ifstream file("books.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        if(b.author == authorName)
        {
            cout << "\n============================\n";
            cout << "Book ID    : " << b.bookID << endl;
            cout << "Title      : " << b.title << endl;
            cout << "Author     : " << b.author << endl;
            cout << "Status     : "
                 << (b.issued ? "Issued" : "Available") << endl;
            cout << "Issued To  : " << b.issuedTo << endl;
            cout << "Issue Date : " << b.issueDate << endl;

            found = true;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nNo Book Found.\n";
    }
}

void viewIssuedBooks()
{
    ifstream file("books.txt");

    Book b;
    bool found = false;

    cout << "\n==============================================================================================\n";
    cout << left
         << setw(8)  << "ID"
         << setw(28) << "Title"
         << setw(20) << "Author"
         << setw(22) << "Issued To"
         << setw(15) << "Issue Date"
         << endl;

    cout << "==============================================================================================\n";

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        if(b.issued)
        {
            found = true;

            cout << left
                 << setw(8)  << b.bookID
                 << setw(28) << b.title
                 << setw(20) << b.author
                 << setw(22) << b.issuedTo
                 << setw(15) << b.issueDate
                 << endl;
        }
    }

    if(!found)
    {
        cout << "\nNo Issued Books Found.\n";
    }

    cout << "==============================================================================================\n";

    file.close();
}

void issueBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Issue: ";
    if(!inputInteger(id))
    return;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        if(b.bookID == id)
        {
            found = true;

            if(b.issued)
            {
                cout << "\nBook is already Issued!\n";
            }
            else
            {
                b.issued = true;

                cin.ignore(1000, '\n');

                int studentID;
                string studentName;

                cout << "Enter Student ID : ";
                cin >> studentID;

                cin.ignore();

                if(!getStudentName(studentID, studentName))
                {
                     cout << "\nStudent Not Found!\n";
                     return;
                }

                b.issuedTo = studentName;

                cout << "Student Name : " << studentName << endl;

                cout << "Enter Issue Date (DD-MM-YYYY) : ";
                getline(cin, b.issueDate);
                saveTransaction(
                    b.issueDate,
                    "ISSUE",
                     b.bookID,
                     b.title,
                     b.issuedTo,
                     0
                    );

                cout << "\nBook Issued Successfully.\n";
            }
        }

        temp << b.bookID << "|"
             << b.title << "|"
             << b.author << "|"
             << b.issued << "|"
             << b.issuedTo << "|"
            << b.issueDate << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if(!found)
    {
        cout << "\nBook Not Found.\n";
    }
}

void returnBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Return: ";
    if(!inputInteger(id))
    return;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

       getline(file, b.title, '|');
       getline(file, b.author, '|');

       file >> b.issued;
       file.ignore();

       getline(file, b.issuedTo, '|');
       getline(file, b.issueDate);

        if(b.bookID == id)
        {
            found = true;

            if(!b.issued)
            {
                cout << "\nBook is already Available!\n";
            }
            else
            {
                string returnDate;

                cin.ignore();

                cout << "Enter Return Date (DD-MM-YYYY) : ";
                getline(cin, returnDate);

                int totalDays = calculateDays(b.issueDate, returnDate);
                if(totalDays < 0)
                {
                    cout << "\nInvalid Return Date!\n";
                    return;
                }

                int fine = 0;

                if(totalDays > 7)
                {
                fine = (totalDays - 7) * 5;
                }

                cout << "\n========== Fine Details ==========\n";
                cout << "Issue Date   : " << b.issueDate << endl;
                cout << "Return Date  : " << returnDate << endl;
                cout << "Days Used    : " << totalDays << endl;
                cout << "Late Days    : " << max(0, totalDays - 7) << endl;
                cout << "Fine         : Rs. " << fine << endl;
                cout << "==================================\n\n";
                saveTransaction(
                    returnDate,
                    "RETURN",
                    b.bookID,
                    b.title,
                    b.issuedTo,
                    fine
                );
                b.issued = false;
                b.issuedTo = "-";
                b.issueDate = "-";
                cout << "\nBook Returned Successfully.\n";
            }
        }

       temp << b.bookID << "|"
             << b.title << "|"
             << b.author << "|"
             << b.issued << "|"
             << b.issuedTo << "|"
            << b.issueDate << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if(!found)
    {
        cout << "\nBook Not Found.\n";
    }
}
void updateBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Update: ";
    if(!inputInteger(id))
    return;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        if(b.bookID == id)
        {
            found = true;

           cin.ignore(1000, '\n');

            cout << "\nEnter New Book Name: ";
            getline(cin, b.title);

            cout << "Enter New Author Name: ";
            getline(cin, b.author);

            cout << "\nBook Updated Successfully.\n";
        }

        temp << b.bookID << "|"
             << b.title << "|"
             << b.author << "|"
             << b.issued << "|"
             << b.issuedTo << "|"
            << b.issueDate << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if(!found)
    {
        cout << "\nBook Not Found.\n";
    }
}

void deleteBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Delete: ";
    if(!inputInteger(id))
    return;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    Book b;

    while(file >> b.bookID)
    {
        file.ignore();

       getline(file, b.title, '|');
       getline(file, b.author, '|');

       file >> b.issued;
       file.ignore();

       getline(file, b.issuedTo, '|');
       getline(file, b.issueDate);

        if(b.bookID == id)
        {
            found = true;
            continue;
        }

        temp << b.bookID << "|"
             << b.title << "|"
             << b.author << "|"
             << b.issued << "|"
             << b.issuedTo << "|"
            << b.issueDate << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if(found)
        cout << "\nBook Deleted Successfully.\n";
    else
        cout << "\nBook Not Found.\n";
}
void dashboard()
{
    
    ifstream file("books.txt");

    Book b;

    int totalBooks = 0;
    int availableBooks = 0;
    int issuedBooks = 0;
    int totalStudents = 0;

    while(file >> b.bookID)
    {
        file.ignore();

        getline(file, b.title, '|');
        getline(file, b.author, '|');

        file >> b.issued;
        file.ignore();

        getline(file, b.issuedTo, '|');
        getline(file, b.issueDate);

        totalBooks++;

        if(b.issued)
            issuedBooks++;
        else
            availableBooks++;
    }

    file.close();
    ifstream studentFile("students.txt");

Student s;

while(studentFile >> s.studentID)
{
    studentFile.ignore();

    getline(studentFile, s.name, '|');
    getline(studentFile, s.department, '|');
    getline(studentFile, s.phone);

    totalStudents++;
}

studentFile.close();

    cout << "\n=====================================\n";
    cout << "         LIBRARY DASHBOARD\n";
    cout << "=====================================\n";

    cout << "Total Books      : " << totalBooks << endl;
    cout << "Available Books  : " << availableBooks << endl;
    cout << "Issued Books     : " << issuedBooks << endl;
    cout << "Total Students   : " << totalStudents << endl;

    cout << "=====================================\n\n";
}
int calculateDays(string issueDate, string returnDate)
{
    int d1, m1, y1;
    int d2, m2, y2;

    sscanf(issueDate.c_str(), "%d-%d-%d", &d1, &m1, &y1);
    sscanf(returnDate.c_str(), "%d-%d-%d", &d2, &m2, &y2);

    int days1 = y1 * 365 + m1 * 30 + d1;
    int days2 = y2 * 365 + m2 * 30 + d2;

    return days2 - days1;
}

void studentMenu()
{
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "       STUDENT MANAGEMENT\n";
        cout << "=====================================\n";

        cout << "1. Add Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Back\n";

        cout << "\nEnter your choice : ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    }while(choice != 5);
}

void addStudent()
{
    Student s;

    cout << "\nEnter Student ID : ";
    cin >> s.studentID;

    ifstream check("students.txt");

    Student temp;

    while(check >> temp.studentID)
    {
        check.ignore();

        getline(check, temp.name, '|');
        getline(check, temp.department, '|');
        getline(check, temp.phone);

        if(temp.studentID == s.studentID)
        {
            cout << "\nStudent ID Already Exists!\n";
            check.close();
            return;
        }
    }

    check.close();

    cin.ignore();

    cout << "Enter Student Name : ";
    getline(cin, s.name);

    cout << "Enter Department : ";
    getline(cin, s.department);

    cout << "Enter Phone Number : ";
    getline(cin, s.phone);

    ofstream file("students.txt", ios::app);

    file << s.studentID << "|"
         << s.name << "|"
         << s.department << "|"
         << s.phone << endl;

    file.close();

    cout << "\nStudent Added Successfully.\n";
}

void viewStudents()
{
    ifstream file("students.txt");

    if(!file)
    {
        cout << "\nNo Students Found.\n";
        return;
    }

    Student s;

    cout << "\n=====================================================================\n";
    cout << left
         << setw(12) << "Student ID"
         << setw(25) << "Name"
         << setw(20) << "Department"
         << setw(15) << "Phone"
         << endl;

    cout << "=====================================================================\n";

    while(file >> s.studentID)
    {
        file.ignore();

        getline(file, s.name, '|');
        getline(file, s.department, '|');
        getline(file, s.phone);

        cout << left
             << setw(12) << s.studentID
             << setw(25) << s.name
             << setw(20) << s.department
             << setw(15) << s.phone
             << endl;
    }

    cout << "=====================================================================\n";

    file.close();
}

void searchStudent()
{
    int id;
    bool found = false;

    cout << "\nEnter Student ID : ";
    if(!inputInteger(id))
    return;

    ifstream file("students.txt");

    Student s;

    while(file >> s.studentID)
    {
        file.ignore();

        getline(file, s.name, '|');
        getline(file, s.department, '|');
        getline(file, s.phone);

        if(s.studentID == id)
        {
            cout << "\n=========== STUDENT FOUND ===========\n";
            cout << "Student ID : " << s.studentID << endl;
            cout << "Name       : " << s.name << endl;
            cout << "Department : " << s.department << endl;
            cout << "Phone      : " << s.phone << endl;
            cout << "=====================================\n";

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nStudent Not Found.\n";
    }
}
void deleteStudent()
{
    int id;
    bool found = false;

    cout << "\nEnter Student ID to Delete : ";
    if(!inputInteger(id))
    return;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    Student s;

    while(file >> s.studentID)
    {
        file.ignore();

        getline(file, s.name, '|');
        getline(file, s.department, '|');
        getline(file, s.phone);

        if(s.studentID == id)
        {
            found = true;
            continue;
        }

        temp << s.studentID << "|"
             << s.name << "|"
             << s.department << "|"
             << s.phone << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout << "\nStudent Deleted Successfully.\n";
    else
        cout << "\nStudent Not Found.\n";
}
bool getStudentName(int id, string &name)
{
    ifstream file("students.txt");

    Student s;

    while(file >> s.studentID)
    {
        file.ignore();

        getline(file, s.name, '|');
        getline(file, s.department, '|');
        getline(file, s.phone);

        if(s.studentID == id)
        {
            name = s.name;
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}
bool inputInteger(int &value)
{
    cin >> value;

    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "\nInvalid Input! Please enter numbers only.\n";

        return false;
    }

    return true;
}
void saveTransaction(string date,
                     string type,
                     int bookID,
                     string title,
                     string student,
                     int fine)
{
    ofstream file("history.txt", ios::app);

    file << date << "|"
         << type << "|"
         << bookID << "|"
         << title << "|"
         << student << "|"
         << "Rs." << fine
         << endl;

    file.close();
}
void viewTransactionHistory()
{
    ifstream file("history.txt");

    if(!file)
    {
        cout << "\nNo Transaction History Found.\n";
        return;
    }

    string date, type, title, student, fine;
    int bookID;

    cout << "\n====================================================================================================\n";

    cout << left
         << setw(15) << "Date"
         << setw(12) << "Type"
         << setw(10) << "Book ID"
         << setw(30) << "Book Title"
         << setw(22) << "Student"
         << setw(10) << "Fine"
         << endl;

    cout << "====================================================================================================\n";

    while(getline(file, date, '|'))
    {
        getline(file, type, '|');

        string id;
        getline(file, id, '|');
        bookID = stoi(id);

        getline(file, title, '|');
        getline(file, student, '|');
        getline(file, fine);

        cout << left
             << setw(15) << date
             << setw(12) << type
             << setw(10) << bookID
             << setw(30) << title
             << setw(22) << student
             << setw(10) << fine
             << endl;
    }

    cout << "====================================================================================================\n";

    file.close();
}
void aboutProject()
{
    cout << "\n========================================================\n";
    cout << "          LIBRARY MANAGEMENT SYSTEM\n";
    cout << "========================================================\n";

    cout << "Version        : 1.0\n";
    cout << "Developer      : Gautam Anand\n";
    cout << "Language       : C++\n";
    cout << "Storage        : File Handling\n";
    cout << "Compiler       : CodeBlocks / VS Code\n";

    cout << "\nModules Included\n";
    cout << "------------------------------\n";
    cout << "[*] Login Authentication\n";
    cout << "[*] Book Management\n";
    cout << "[*] Student Management\n";
    cout << "[*] Issue / Return Book\n";
    cout << "[*] Fine Calculation\n";
    cout << "[*] Transaction History\n";
    cout << "[*] Dashboard\n";
    cout << "[*] Input Validation\n";

    cout << "\nThank You for Using this Project.\n";
    cout << "========================================================\n";
}