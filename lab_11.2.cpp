#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include "Windows.h"

using namespace std;

// Читання файлу в один рядок (з переносами)
string readFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open())
        throw runtime_error("Не вдалося відкрити файл для читання");

    string content, line;
    while (getline(fin, line)) {
        if (!content.empty()) content += "\n";
        content += line;
    }
    return content;
}

// Видалення початкових і кінцевих пробілів
string trimSpaces(const string& s) {
    if (s.empty()) return s;

    size_t start = s.find_first_not_of(' ');
    size_t end = s.find_last_not_of(' ');

    return s.substr(start, end - start + 1);
}

// Стиснення внутрішніх пробілів
string compressInnerSpaces(const string& s) {
    string result;
    bool space = false;

    for (char c : s) {
        if (c == ' ') {
            if (!space) {
                result += ' ';
                space = true;
            }
        }
        else {
            result += c;
            space = false;
        }
    }
    return result;
}

// Повна обробка
string processText(const string& text) {
    return compressInnerSpaces(trimSpaces(text));
}

// Запис у файл
void writeFile(const string& filename, const string& data) {
    ofstream fout(filename);
    if (!fout.is_open())
        throw runtime_error("Не вдалося відкрити файл для запису");

    fout << data;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    try {
        string inputFile = "t1.txt";
        string outputFile = "t2.txt";

        // 1. Читаємо t1
        string text = readFile(inputFile);

        // 2. Виводимо вміст t1
        cout << "----- Вміст t1.txt -----\n";
        cout << text << "\n\n";

        // 3. Обробляємо
        string result = processText(text);

        // 4. Записуємо в t2
        writeFile(outputFile, result);

        // 5. Виводимо вміст t2
        cout << "----- Вміст t2.txt -----\n";
        cout << result << "\n";

    }
    catch (exception& e) {
        cerr << "Помилка: " << e.what() << endl;
    }

    return 0;
}
