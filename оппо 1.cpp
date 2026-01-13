#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <clocale>
using namespace std;

class ProductArrival {
private:
    string date;
    string productName;
    int quantity;

public:
    ProductArrival(const string& date, const string& productName, int quantity)
        : date(date), productName(productName), quantity(quantity) {
    }

    void print() const {
        cout << "Поступление товаров" << endl << "Дата поступления: " << date << endl << "Название товара: " << productName << endl << "Количество товара: " << quantity << endl;
    }
};

class Parser {
private:
    string input;
    size_t pos;

    void skipSpaces() {
        while (pos < input.length() && input[pos] == ' ') {
            pos++;
        }
    }

    string parseString() {
        if (pos >= input.length() || input[pos] != '"') {
            return "";
        }

        pos++;          
        string result;

        while (pos < input.length() && input[pos] != '"') {
            result += input[pos];
            pos++;
        }

        if (pos < input.length() && input[pos] == '"') {
            pos++;      
        }

        return result;
    }

    string parseDate() {
        string result;
        int dotsCount = 0;
        int digitsCount = 0;

        while (pos < input.length()) {
            if (isdigit(input[pos])) {
                result += input[pos];
                digitsCount++;
                pos++;
            }
            else if (input[pos] == '.') {             //Проверяем, что после точки должны идти цифры
                if (dotsCount >= 2) {
                    break;                            // уже 2 точки, формат гггг.мм.дд
                }
                result += input[pos];
                dotsCount++;
                pos++;
            }
            else {
                break; 
            }
        }

        return result;
    }

    int parseInteger() {
        string result;

        while (pos < input.length() && isdigit(input[pos])) {
            result += input[pos];
            pos++;
        }

        return !result.empty() ? stoi(result) : 0;
    }

public:
    Parser(const string& inputStr) : input(inputStr), pos(0) {}

    ProductArrival parseProductArrival() {
        skipSpaces();

        // дата
        string date = parseDate();

        skipSpaces();

        // название товара
        string productName = parseString();

        skipSpaces();

        // количество
        int quantity = parseInteger();

        return ProductArrival(date, productName, quantity);
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    vector<string> testCases = {
        "2024.03.15 \"Ноутбук Lenovo\" 25",
        "2023.12.01   \"Смартфон Samsung\" 100",
        "2024.01.20 \"Наушники беспроводные\" 50",
        "2024.05.10  \"Мышь компьютерная\"  30",
        "2023.11.30 \"Клавиатура механическая\" 75"
    };

    cout << "Программа поступления товаров" << endl;
    cout << "======================================" << endl << endl;

    for (const auto& testCase : testCases) {
        cout << "Входная строка: " << testCase << endl;
        cout << "Результат: ";

        Parser parser(testCase);
        ProductArrival arrival = parser.parseProductArrival();
        arrival.print();

        cout << endl;
    }

    // Дополнительный тест с вводом от пользователя
    cout << "\nПроверка пользовательского ввода" << endl;
    cout << "Введите данные в формате: гггг.мм.дд \"Название товара\" количество" << endl;
    cout << "Пример: 2024.05.15 \"Монитор\" 12" << endl;
    cout << "> ";

    string userInput;
    getline(cin, userInput);

    if (!userInput.empty()) {
        Parser userParser(userInput);
        ProductArrival userArrival = userParser.parseProductArrival();
        cout << "Результат: " << endl;
        userArrival.print();
    }

    return 0;
}