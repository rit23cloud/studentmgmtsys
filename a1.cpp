#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

class Student
{
public:
    int id;
    char name[30];
    int age;
    char course[30];
};

// Add Student
void addStudent()
{
    Student s;

    ofstream file("students.txt", ios::app);

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cout << "Enter Name: ";
    cin >> s.name;

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Course: ";
    cin >> s.course;

    file << s.id << " "
         << s.name << " "
         << s.age << " "
         << s.course << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}
void displayStudents()
{
    Student s;

    ifstream file("students.txt");

    if(!file)
    {
        cout << "\nNo Records Found!\n";
        return;
    }

    bool found = false;

    cout << "\n========== STUDENT RECORDS ==========\n";

    while(file >> s.id >> s.name >> s.age >> s.course)
    {
        found = true;

        cout << "\nStudent ID : " << s.id;
        cout << "\nName       : " << s.name;
        cout << "\nAge        : " << s.age;
        cout << "\nCourse     : " << s.course;
        cout << "\n------------------------------";
    }

    if(!found)
    {
        cout << "\nNo Student Records Available!\n";
    }

    file.close();
}
void searchStudent()
{
    Student s;

    int searchId;

    bool found = false;

    cout << "\nEnter Student ID: ";
    cin >> searchId;

    ifstream file("students.txt");

    while(file >> s.id >> s.name >> s.age >> s.course)
    {
        if(s.id == searchId)
        {
            found = true;

            cout << "\nStudent Found!\n";

            cout << "ID      : " << s.id << endl;
            cout << "Name    : " << s.name << endl;
            cout << "Age     : " << s.age << endl;
            cout << "Course  : " << s.course << endl;

            break;
        }
    }

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}
void updateStudent()
{
    Student s;
    int searchId;
    bool found = false;

    cout << "\nEnter Student ID to Update: ";
    cin >> searchId;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while(file >> s.id >> s.name >> s.age >> s.course)
    {
        if(s.id == searchId)
        {
            found = true;

            cout << "\nEnter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Course: ";
            cin >> s.course;
        }

        temp << s.id << " "
             << s.name << " "
             << s.age << " "
             << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt","students.txt");

    if(found)
        cout << "\nRecord Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}
void deleteStudent()
{
    Student s;
    int searchId;
    bool found = false;

    cout << "\nEnter Student ID to Delete: ";
    cin >> searchId;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while(file >> s.id >> s.name >> s.age >> s.course)
    {
        if(s.id == searchId)
        {
            found = true;
            continue;
        }

        temp << s.id << " "
             << s.name << " "
             << s.age << " "
             << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt","students.txt");

    if(found)
        cout << "\nRecord Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}int main()
{
    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n   STUDENT MANAGEMENT SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}