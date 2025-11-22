#include <iostream>
#include <fstream>
#include <string>
#include <locale>
#include <codecvt>
using namespace std;

// Проверяем, является ли символ знаком препинания
bool isPunctuation(wchar_t ch) {
    wstring punct = L".,!?;:-\"()";
    return punct.find(ch) != wstring::npos;
}

int main() {
    setlocale(LC_ALL, "");

    wifstream fin("input.txt");
    wofstream fout("output.txt");

    locale utf8_locale(locale(), new codecvt_utf8<wchar_t>);
    fin.imbue(utf8_locale);
    fout.imbue(utf8_locale);

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Не удалось открыть файлы!" << endl;
        return 1;
    }

    wstring word;
    while (fin >> word) {
        int left = 0;
        int right = word.length() - 1;

        while (left < right) {
            if (isPunctuation(word[left])) {
                left++;
            } else if (isPunctuation(word[right])) {
                right--;
            } else {
                wchar_t tmp = word[left];
                word[left] = word[right];
                word[right] = tmp;
                left++;
                right--;
            }
        }

        fout << word << L" ";
    }

    cout << "Файл записан в output.txt" << endl;
    return 0;
}
