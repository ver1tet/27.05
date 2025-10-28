#include <iostream>
#include <string>
using namespace std;


class Student {
private:
    char* name;
    int age;

public:
    Student() : Student(nullptr, 0) {}

    Student(char* n) : Student(n, 0) {}

    Student(char* n, int a) {
        SetName(n);
        age = a;
    }

    Student(const Student& other) {
        SetName(other.name);
        age = other.age;
    }

    ~Student() {
        if (name != nullptr) delete[] name;
    }

    void SetName(char* n) {
        if (n == nullptr) name = nullptr;
        else {
            int len = strlen(n) + 1;
            name = new char[len];
            strcpy_s(name, len, n);
        }
    }

    char* GetName() { return name; }
    int GetAge() { return age; }

    void Show() {
        cout << "Ім'я: " << (name ? name : "Невідомо")
            << ", Вік: " << age << endl;
    }
};


class Group {
private:
    char* groupName;
    Student* students;
    int size;
    int capacity;

public:
    Group() : Group(nullptr) {}

    Group(char* name) {
        SetName(name);
        size = 0;
        capacity = 2;
        students = new Student[capacity];
    }

    ~Group() {
        if (groupName != nullptr) delete[] groupName;
        if (students != nullptr) delete[] students;
    }

    void SetName(char* n) {
        if (n == nullptr) groupName = nullptr;
        else {
            int len = strlen(n) + 1;
            groupName = new char[len];
            strcpy_s(groupName, len, n);
        }
    }

    void AddStudent(Student s) {
        if (size >= capacity) {
            capacity *= 2;
            Student* newArr = new Student[capacity];
            for (int i = 0; i < size; i++)
                newArr[i] = students[i];
            delete[] students;
            students = newArr;
        }
        students[size++] = s;
    }

    void RemoveStudent(int index) {
        if (index < 0 || index >= size) {
            cout << "Невірний індекс!" << endl;
            return;
        }
        for (int i = index; i < size - 1; i++)
            students[i] = students[i + 1];
        size--;
    }

    void ShowStudents() {
        cout << "Група: " << (groupName ? groupName : "Без назви") << endl;
        for (int i = 0; i < size; i++) {
            cout << i + 1 << ". ";
            students[i].Show();
        }
        if (size == 0)
            cout << "Студентів немає." << endl;
    }
};


int main() {
    setlocale(0, "");

    Group* group = nullptr;

    int choice;
    do {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Створити нову групу\n";
        cout << "2. Додати студента\n";
        cout << "3. Видалити студента\n";
        cout << "4. Показати всіх студентів\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        if (choice == 1) {
            char name[50];
            cout << "Введіть назву групи: ";
            cin >> name;
            if (group != nullptr) delete group;
            group = new Group(name);
        }
        else if (choice == 2) {
            if (group == nullptr) {
                cout << "Спочатку створіть групу!\n";
                continue;
            }
            char name[50];
            int age;
            cout << "Ім'я студента: ";
            cin >> name;
            cout << "Вік: ";
            cin >> age;
            Student s(name, age);
            group->AddStudent(s);
        }
        else if (choice == 3) {
            if (group == nullptr) {
                cout << "Спочатку створіть групу!\n";
                continue;
            }
            int idx;
            cout << "Введіть номер студента для видалення: ";
            cin >> idx;
            group->RemoveStudent(idx - 1);
        }
        else if (choice == 4) {
            if (group == nullptr) {
                cout << "Спочатку створіть групу!\n";
                continue;
            }
            group->ShowStudents();
        }
    } while (choice != 0);

    delete group;
    return 0;
}
