//ЛР 12.3 B

#include <iostream>
#include "Students.h"

using namespace std;

int main()
{
    char fname[100];                         // ім'я файлу студентів
    cout << "enter file name: "; cin >> fname;
    char iname[100];                         // ім'я індексного файлу
    cout << "enter index file name: "; cin >> iname;

    char ch;                                 // пункт меню
    do
    {
        cout << endl;
        cout << "Select:" << endl;
        cout << "[1] - create file (enter students);" << endl;
        cout << "[2] - print file as table;" << endl;
        cout << "[3] - physical sort of the file;" << endl;
        cout << "[4] - build index file;" << endl;
        cout << "[5] - print file by index file;" << endl;
        cout << "[6] - binary search (by index file)." << endl << endl;
        cout << "[0] - exit." << endl << endl;
        cout << "Your choice: "; cin >> ch;
        cout << endl;

        switch (ch)
        {
        case '0':
            break;
        case '1':
            CreateBIN(fname);
            cout << "Build the index file again (item 4)." << endl;   // файл змінився – індекс застарів
            break;
        case '2':
            PrintBIN(fname);
            break;
        case '3':
            SortBIN(fname);
            cout << "Build the index file again (item 4)." << endl;   // записи змінили місця – індекс застарів
            break;
        case '4':
            BuildIndex(fname, iname);
            break;
        case '5':
            PrintIndexed(fname, iname);
            break;
        case '6':
        {
            Student key = InputKey();                         // ввели, кого шукати
            PrintSearchResult(BinSearch(fname, iname, key));
            break;
        }
        default:
            cout << "Error input! ";
        }
    } while (ch != '0');

    return 0;
}