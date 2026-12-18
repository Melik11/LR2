#pragma once
#include "svg.hpp"

string ask(string prompt) {
    cout << prompt << ": ";
    string s;
    do {
        if (!getline(cin, s)) throw "Ввод завершён.";
    } while (s.empty());
    return s;
}

double number(string prompt, double low = -100000, double high = 100000) {
    while (true) {
        istringstream input(ask(prompt));
        double x;
        char extra;
        if (input >> x && !(input >> extra) && x >= low && x <= high) {
            return x;
        }
        cout << "Введите число от " << low << " до " << high << ".\n";
    }
}

int integer(string prompt, int low, int high) {
    while (true) {
        istringstream input(ask(prompt));
        int x;
        char extra;
        if (input >> x && !(input >> extra) && x >= low && x <= high) {
            return x;
        }
        cout << "Введите целое число от " << low << " до " << high << ".\n";
    }
}

bool validColor(string s) {
    if (s.empty()) return false;

    string names[] = {"black", "white", "red", "green", "blue", "yellow",
                      "orange", "pink", "purple", "gray", "grey", "brown",
                      "cyan", "magenta", "gold", "navy", "lime", "teal",
                      "silver", "maroon", "olive", "aqua", "fuchsia",
                      "turquoise", "violet", "coral", "indigo", "tomato",
                      "skyblue", "none"};
    for (const string& name : names) {
        if (s == name) return true;
    }

    if (s[0] == '#') {
        if (s.size() != 4 && s.size() != 7) return false;
        return s.find_first_not_of("0123456789abcdefABCDEF", 1) == string::npos;
    }

    if (s.substr(0, 4) != "rgb(" || s.back() != ')') return false;
    istringstream in(s.substr(4, s.size()-5));
    int red, green, blue;
    char comma1, comma2, extra;
    if (!(in >> red >> comma1 >> green >> comma2 >> blue)) return false;
    if (in >> extra) return false;
    if (comma1 != ',' || comma2 != ',') return false;
    return red >= 0 && red <= 255 && green >= 0 && green <= 255
        && blue >= 0 && blue <= 255;
}

string color(string prompt, bool allowNone = true) {
    while (true) {
        string s = ask(prompt);
        if (validColor(s) && (allowNone || s!="none")) return s;
        cout << "Примеры цвета: red, #abc, #123456, rgb(0,100,255).\n";
    }
}

string gradientId() {
    string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_";
    while (true) {
        string s = ask("ID градиента");
        if (!s.empty() && letters.find(s[0]) != string::npos &&
            s.find_first_not_of(letters+"0123456789-")==string::npos) return s;
        cout << "Начните с латинской буквы. Пример: grad1.\n";
    }
}
