//Students.cpp


#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include "Students.h"

using namespace std;

const char* SpecialtyName(Specialty s)       // повертає назву спеціальності
{
    switch (s)
    {
    case INFORMATICS:         return "Informatics";
    case COMPUTER_SCIENCE:    return "Computer Science";
    case MATH_ECONOMICS:      return "Math & Economics";
    case LABOR_TRAINING:      return "Labor Training";
    case PHYSICS_INFORMATICS: return "Physics & Informatics";
    }
    return "";
}

int InputInt(const char* prompt, int minV, int maxV)   // вводить ціле число від minV до maxV
{
    int x;
    while (true)                             // повторюємо, поки не введуть правильно
    {
        cout << prompt;
        if (cin >> x && x >= minV && x <= maxV)    // ввели число і воно в межах
            return x;
        cin.clear();                         // скинули стан помилки потоку
        cin.ignore(32767, '\n');             // викинули неправильно введені символи
        cout << "Error input! Enter a number from " << minV << " to " << maxV << "." << endl;
    }
}

void CreateBIN(char* fname)                  // створення файлу студентів з клавіатури
{
    ofstream f(fname, ios::binary);          // відкрили файл для запису
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    char ch;                                 // відповідь – чи продовжувати введення
    do
    {
        Student s = {};                      // порожній запис (усі поля обнулені)

        cout << endl;
        cout << "surname: "; cin >> setw(sizeof(s.surname)) >> s.surname;   // setw – щоб не вийти за масив
        s.course = InputInt("course (1-6): ", 1, 6);

        cout << "specialty:" << endl;
        for (int i = INFORMATICS; i <= PHYSICS_INFORMATICS; i++)   // виводимо варіанти вибору
            cout << "  " << i + 1 << " - " << SpecialtyName((Specialty)i) << endl;
        s.specialty = (Specialty)(InputInt("choose specialty (1-5): ", 1, 5) - 1);

        s.physics = InputInt("physics (1-5): ", 1, 5);
        s.math = InputInt("math (1-5): ", 1, 5);

        switch (s.specialty)                 // третя оцінка залежить від спеціальності
        {
        case COMPUTER_SCIENCE:
            s.programming = InputInt("programming (1-5): ", 1, 5);
            break;
        case INFORMATICS:
            s.numericalMethods = InputInt("numerical methods (1-5): ", 1, 5);
            break;
        default:
            s.pedagogy = InputInt("pedagogy (1-5): ", 1, 5);
        }

        if (!f.write((char*)&s, sizeof(Student)))    // записали студента у файл
            cerr << "Error writing file." << endl;

        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}

void PrintLine()                             // виводить рядок з '=' (межа таблиці)
{
    cout << setfill('=') << setw(114) << "" << setfill(' ') << endl;
}

void PrintTableHeader()                      // заголовок і шапка таблиці
{
    PrintLine();
    cout << "                                              STUDENTS TABLE" << endl;
    PrintLine();
    cout << "| " << setw(3) << right << "No"
        << " | " << setw(15) << left << "Surname"
        << " | " << setw(6) << right << "Course"
        << " | " << setw(21) << left << "Specialty"
        << " | " << setw(7) << right << "Physics"
        << " | " << setw(4) << right << "Math"
        << " | " << setw(11) << right << "Programming"
        << " | " << setw(11) << right << "Num.methods"
        << " | " << setw(8) << right << "Pedagogy"
        << " |" << endl;
    PrintLine();
}

void PrintStudentRow(const Student& s, int number)   // один рядок таблиці
{
    cout << "| " << setw(3) << right << number
        << " | " << setw(15) << left << s.surname
        << " | " << setw(6) << right << s.course
        << " | " << setw(21) << left << SpecialtyName(s.specialty)
        << " | " << setw(7) << right << s.physics
        << " | " << setw(4) << right << s.math;

    // у рядку заповнена лише одна з трьох клітинок третьої оцінки
    cout << " | " << setw(11) << right;
    if (s.specialty == COMPUTER_SCIENCE) cout << s.programming; else cout << "";
    cout << " | " << setw(11) << right;
    if (s.specialty == INFORMATICS) cout << s.numericalMethods; else cout << "";
    cout << " | " << setw(8) << right;
    if (s.specialty != COMPUTER_SCIENCE && s.specialty != INFORMATICS) cout << s.pedagogy; else cout << "";
    cout << " |" << endl;
}

void PrintBIN(char* fname)                   // виведення файлу у вигляді таблиці
{
    ifstream f(fname, ios::binary);          // відкрили файл для зчитування
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    PrintTableHeader();
    Student s;
    int i = 0;                               // порядковий номер студента
    while (f.read((char*)&s, sizeof(Student)))   // поки можна прочитати студента
        PrintStudentRow(s, ++i);
    PrintLine();
}

int CompareStudents(const Student& a, const Student& b)   // порівнює двох студентів за ключем
{
    if (a.physics != b.physics)                // в першу чергу – за оцінкою з фізики
        return a.physics - b.physics;
    if (a.specialty != b.specialty)            // в другу чергу – за назвою спеціальності
        return (int)a.specialty - (int)b.specialty;   // (перелік уже в алфавітному порядку назв)
    return strcmp(a.surname, b.surname);       // в останню чергу – за прізвищем
}

int CountRecords(char* fname, int recordSize)  // кількість записів = розмір файлу / розмір запису
{
    ifstream f(fname, ios::binary);
    if (!f)
        return -1;                             // файл не вдалося відкрити
    f.seekg(0, ios::end);                      // стали в кінець файлу
    return (int)f.tellg() / recordSize;        // позиція в кінці = розмір файлу в байтах
}

// ---- прямий доступ до записів файлу студентів ----
Student fReadStudent(fstream& f, const int i)
{
    Student s;
    f.seekg(i * (long)sizeof(Student));        // встановили вказівник на i-й запис
    f.read((char*)&s, sizeof(Student));        // прочитали запис
    return s;
}

void fWriteStudent(fstream& f, const int i, const Student& s)
{
    f.seekp(i * (long)sizeof(Student));        // встановили вказівник на i-й запис
    f.write((char*)&s, sizeof(Student));       // записали запис
}

void fChangeStudent(fstream& f, const int i, const int j)   // міняє місцями i-й та j-й записи
{
    Student a = fReadStudent(f, i);
    Student b = fReadStudent(f, j);
    fWriteStudent(f, i, b);
    fWriteStudent(f, j, a);
}

// ---- прямий доступ до чисел індексного файлу ----
int fReadInt(fstream& f, const int i)
{
    int x;
    f.seekg(i * (long)sizeof(int));
    f.read((char*)&x, sizeof(int));
    return x;
}

void fWriteInt(fstream& f, const int i, const int x)
{
    f.seekp(i * (long)sizeof(int));
    f.write((char*)&x, sizeof(int));
}

void SortBIN(char* fname)                    // фізичне впорядкування файлу
{                                            // (записи міняються місцями у самому файлі)
    fstream f(fname, ios::binary | ios::in | ios::out);   // і читання, і запис
    if (!f)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    f.seekg(0, ios::end);
    int size = (int)f.tellg() / (int)sizeof(Student);     // кількість записів
    f.seekg(0, ios::beg);

    for (int i0 = 1; i0 < size; i0++)        // метод "бульбашки"
        for (int i1 = 0; i1 < size - i0; i1++)
        {
            Student a = fReadStudent(f, i1);
            Student b = fReadStudent(f, i1 + 1);
            if (CompareStudents(a, b) > 0)   // якщо сусідні записи стоять у неправильному порядку
                fChangeStudent(f, i1, i1 + 1);
        }

    f.seekp(0, ios::end);
}

void SortIndex(char* fname, char* iname)     // впорядковує індексний файл:
{                                            // файл студентів не змінюється, міняються лише номери
    fstream f(fname, ios::binary | ios::in);              // файл студентів – лише читаємо
    fstream idx(iname, ios::binary | ios::in | ios::out); // індексний файл – читаємо і пишемо
    if (!f || !idx)
    {
        cerr << "Error opening files" << endl;
        return;
    }

    int size = CountRecords(iname, sizeof(int));          // кількість номерів в індексі

    for (int i0 = 1; i0 < size; i0++)
        for (int i1 = 0; i1 < size - i0; i1++)
        {
            int a = fReadInt(idx, i1);                    // номер запису, що стоїть на i1
            int b = fReadInt(idx, i1 + 1);                // номер запису, що стоїть на i1+1
            Student sa = fReadStudent(f, a);              // самі записи беремо з файлу студентів
            Student sb = fReadStudent(f, b);
            if (CompareStudents(sa, sb) > 0)              // якщо порядок неправильний –
            {                                             // міняємо місцями лише номери
                fWriteInt(idx, i1, b);
                fWriteInt(idx, i1 + 1, a);
            }
        }
}

void BuildIndex(char* fname, char* iname)    // побудова індексного файлу
{
    int n = CountRecords(fname, sizeof(Student));         // кількість студентів у файлі
    if (n < 0)
    {
        cerr << "Error opening file '" << fname << "'" << endl;
        return;
    }

    {
        ofstream g(iname, ios::binary);                   // створили індексний файл
        if (!g)
        {
            cerr << "Error opening file '" << iname << "'" << endl;
            return;
        }
        for (int i = 0; i < n; i++)                       // спочатку записуємо номери 0, 1, 2, ...
            g.write((char*)&i, sizeof(int));
    }                                                     // тут файл g закривається

    SortIndex(fname, iname);                              // і впорядковуємо ці номери
}

void PrintIndexed(char* fname, char* iname)  // вивід файлу в порядку, який задає індексний файл
{
    fstream f(fname, ios::binary | ios::in);
    fstream idx(iname, ios::binary | ios::in);
    if (!f || !idx)
    {
        cerr << "Error opening files (build the index first)" << endl;
        return;
    }

    int size = CountRecords(iname, sizeof(int));
    PrintTableHeader();
    for (int i = 0; i < size; i++)
    {
        int pos = fReadInt(idx, i);                       // номер запису з індексного файлу
        Student s = fReadStudent(f, pos);                 // сам запис з файлу студентів
        PrintStudentRow(s, pos + 1);                      // No у таблиці – номер у файлі
    }
    PrintLine();
}

Student InputKey()                           // вводить дані студента, якого шукаємо
{
    Student key = {};
    cout << "surname: "; cin >> setw(sizeof(key.surname)) >> key.surname;

    cout << "specialty:" << endl;
    for (int i = INFORMATICS; i <= PHYSICS_INFORMATICS; i++)
        cout << "  " << i + 1 << " - " << SpecialtyName((Specialty)i) << endl;
    key.specialty = (Specialty)(InputInt("choose specialty (1-5): ", 1, 5) - 1);

    key.physics = InputInt("physics (1-5): ", 1, 5);
    return key;
}

int BinSearch(char* fname, char* iname, const Student& key)
{                                            // повертає номер запису у файлі або -1, якщо не знайдено
    fstream f(fname, ios::binary | ios::in);
    fstream idx(iname, ios::binary | ios::in);
    if (!f || !idx)
    {
        cerr << "Error opening files (build the index first)" << endl;
        return -1;
    }

    int L = 0;                                            // ліва межа пошуку (в індексному файлі)
    int R = CountRecords(iname, sizeof(int)) - 1;         // права межа пошуку
    while (L <= R)
    {
        int m = (L + R) / 2;                              // середина
        int pos = fReadInt(idx, m);                       // номер запису з індексного файлу
        Student s = fReadStudent(f, pos);                 // студент, що стоїть посередині
        int c = CompareStudents(s, key);
        if (c == 0)
            return pos;                                   // знайшли
        if (c < 0)
            L = m + 1;                                    // шукане – правіше
        else
            R = m - 1;                                    // шукане – лівіше
    }
    return -1;                                            // не знайшли
}

void PrintSearchResult(int pos)
{
    if (pos >= 0)
        cout << "Student found: record No " << pos + 1 << " in the file." << endl;
    else
        cout << "Student not found." << endl;
}