#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <cctype>

using namespace std;


const string MORSE[26] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",
    ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",
    "...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.."
};


string textToMorse(const string& text) {
    stringstream ss(text);
    string word, result;
    bool firstWord = true;

    while (ss >> word) {
        if (!firstWord) result += " / ";
        firstWord = false;

        bool firstLetter = true;
        for (char c : word) {
            c = toupper(c);
            if (c < 'A' || c > 'Z') continue;   
            if (!firstLetter) result += " ";
            firstLetter = false;
            result += MORSE[c - 'A'];
        }
    }
    return result;
}


string morseToText(const string& morse) {

    map<string, char> decode;
    for (int i = 0; i < 26; i++) decode[MORSE[i]] = 'A' + i;
stringstream ss(morse);
    string code, result;

    while (ss >> code) {
        if (code == "/") {
            result += ' ';
        } else if (decode.count(code)) {
            result += decode[code];
        } else {
            result += '?';                      
    }
        }
    return result;
}

int main() {
    cout << "1 - текст в азбуку Морзе\n";
    cout << "2 - азбука Морзе в текст\n";
    cout << "Выберите режим: ";

    int mode;
    cin >> mode;
    cin.ignore();                               
    string line;
    if (mode == 1) {
        cout << "Введите текст: ";
        getline(cin, line);
        cout << textToMorse(line) << endl;
    } else if (mode == 2) {
        cout << "Введите код Морзе: ";
        getline(cin, line);
        cout << morseToText(line) << endl;
    } else {
        cout << "Неверный режим" << endl;
    }
    return 0;
}
