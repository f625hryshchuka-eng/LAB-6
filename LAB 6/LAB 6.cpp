#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include "SelectionSort.h"
#include "CheckSum.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

struct Point {
    int x;
    int y;
};

ostream& operator<<(ostream& os, const Point& p) {
    return os << "(" << p.x << "; " << p.y << ")";
}

template <typename T>
T readValue(const string& prompt) {
    T x = T();
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return x;
        }
        if (cin.eof()) throw runtime_error("введення завершено");
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        cout << "Помилка: некоректне значення, спробуйте ще раз.\n";
    }
}

int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        int v = readValue<int>(prompt);
        if (v >= lo && v <= hi) return v;
        cout << "Помилка: число має бути від " << lo << " до " << hi << ".\n";
    }
}

template <typename T>
void sortDemo(const string& typeName) {
    int n = readInt("Кількість елементів n (1..20): ", 1, 20);
    vector<T> a(n);
    for (int i = 0; i < n; ++i)
        a[i] = readValue<T>("  a[" + to_string(i) + "] = ");

    cout << "\nПочатковий масив (" << typeName << "):\n  ";
    printArray(a.data(), n);

    selectionSort(a.data(), n);
    cout << "Сортування вибіркою за зростанням:\n  ";
    printArray(a.data(), n);

    selectionSort(a.data(), n, false);
    cout << "Сортування вибіркою за спаданням:\n  ";
    printArray(a.data(), n);
}

void cstringDemo() {
    const char* words[] = { "kiwi", "banana", "apple", "cherry", "date" };
    const int n = 5;
    cout << "Масив C-рядків:\n  ";
    printArray(words, n);
    selectionSort(words, n);
    cout << "Після сортування (спеціалізація для const char*):\n  ";
    printArray(words, n);
}

template <typename T>
void checkSumDemo(const string& typeName) {
    T v = readValue<T>("Введіть значення типу " + typeName + ": ");
    CheckSum<T> cs(v);
    cout << "\n";
    cs.print(cout);
}

void checkSumPointDemo() {
    Point p;
    p.x = readValue<int>("Введіть x: ");
    p.y = readValue<int>("Введіть y: ");
    CheckSum<Point> cs(p);
    cout << "\n";
    cs.print(cout);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif

    cout << "Лабораторна робота №6. Шаблони функцій і класів (варіант 8)\n";

    try {
        while (true) {
            cout << "\n================ МЕНЮ ================\n"
                << "Завдання 1: шаблонна функція selectionSort\n"
                << "  1 - сортування масиву int\n"
                << "  2 - сортування масиву double\n"
                << "  3 - сортування масиву слів (string)\n"
                << "  4 - сортування C-рядків (спеціалізація const char*)\n"
                << "Завдання 2: шаблонний клас CheckSum<T>\n"
                << "  5 - контрольна сума int\n"
                << "  6 - контрольна сума double\n"
                << "  7 - контрольна сума char\n"
                << "  8 - контрольна сума структури Point\n"
                << "  0 - вихід\n";
            int choice = readInt("Ваш вибір: ", 0, 8);
            if (choice == 0) break;
            cout << "\n";

            switch (choice) {
            case 1: sortDemo<int>("int");                break;
            case 2: sortDemo<double>("double");          break;
            case 3: sortDemo<string>("string");          break;
            case 4: cstringDemo();                       break;
            case 5: checkSumDemo<int>("int");            break;
            case 6: checkSumDemo<double>("double");      break;
            case 7: checkSumDemo<char>("char");          break;
            case 8: checkSumPointDemo();                 break;
            }
        }
    }
    catch (const runtime_error& e) {
        cout << "\nРоботу завершено: " << e.what() << ".\n";
    }
    return 0;
}