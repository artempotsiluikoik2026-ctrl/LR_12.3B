//Students.h

#pragma once

// Спеціальності. Порядок у переліку = алфавітний порядок їх назв
// (Інформатика, Комп'ютерні науки, Математика та економіка,
//  Трудове навчання, Фізика та інформатика), тому порівнювати
// спеціальності "за назвою" можна просто за значенням переліку
enum Specialty
{
    INFORMATICS,           // Інформатика
    COMPUTER_SCIENCE,      // Комп'ютерні науки
    MATH_ECONOMICS,        // Математика та економіка
    LABOR_TRAINING,        // Трудове навчання
    PHYSICS_INFORMATICS    // Фізика та інформатика
};

// Запис файлу. Рядок string у структуру для бінарного файлу класти не можна,
// тому прізвище – масив символів
struct Student
{
    char surname[64];      // прізвище
    int course;            // курс
    Specialty specialty;   // спеціальність
    int physics;           // оцінка з фізики
    int math;              // оцінка з математики
    union                  // третя оцінка: у пам'яті є лише одна з трьох
    {
        int programming;        // з програмування (Комп'ютерні науки)
        int numericalMethods;   // з чисельних методів (Інформатика)
        int pedagogy;           // з педагогіки (всі інші спеціальності)
    };
};

const char* SpecialtyName(Specialty s);                    // назва спеціальності
int InputInt(const char* prompt, int minV, int maxV);      // введення цілого з перевіркою
void CreateBIN(char* fname);                               // створення файлу студентів
void PrintBIN(char* fname);                                // вивід файлу у вигляді таблиці

// ---- завдання 12.3, варіант 11 ----
// порівняння: 1) оцінка з фізики, 2) назва спеціальності, 3) прізвище (за зростанням)
int CompareStudents(const Student& a, const Student& b);   // <0: a перед b; 0: рівні; >0: a після b
int CountRecords(char* fname, int recordSize);             // кількість записів у файлі
void SortBIN(char* fname);                                 // 1) фізичне впорядкування файлу
void BuildIndex(char* fname, char* iname);                 // 2) побудова індексного файлу
void PrintIndexed(char* fname, char* iname);               //    вивід файлу за індексним файлом
Student InputKey();                                        // введення ключа для пошуку
int BinSearch(char* fname, char* iname, const Student& key);   // 3) бінарний пошук (за індексним файлом)
void PrintSearchResult(int pos);                           // вивід результату пошуку