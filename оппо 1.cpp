#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <clocale>
#include <algorithm>
#include <regex>
#include <ctime>

using namespace std;

// =============================================
// Класс для хранения информации о поступлении товара
// =============================================
class ProductArrival {
private:
    string date;        // Дата в формате ГГГГ.ММ.ДД
    string productName; // Название товара
    int quantity;       // Количество товара
    double price;       // Цена товара (добавлено для фильтрации)

public:
    // Конструктор
    ProductArrival(const string& date, const string& productName, int quantity, double price = 0.0)
        : date(date), productName(productName), quantity(quantity), price(price) {
    }

    // Метод для вывода информации
    void print() const {
        cout << "Поступление товаров" << endl
             << "Дата поступления: " << date << endl
             << "Название товара: " << productName << endl
             << "Количество товара: " << quantity << endl
             << "Цена: " << price << " руб." << endl;
    }

    // Геттеры для доступа к приватным полям
    string getDate() const { return date; }
    string getProductName() const { return productName; }
    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }

    // Сеттер для цены
    void setPrice(double newPrice) { price = newPrice; }

    // Метод для преобразования даты в объект tm (для сортировки)
    tm getDateAsTm() const {
        tm result = {};
        sscanf(date.c_str(), "%d.%d.%d", &result.tm_year, &result.tm_mon, &result.tm_mday);
        result.tm_year -= 1900; // Год с 1900
        result.tm_mon -= 1;     // Месяцы 0-11
        return result;
    }

    // Оператор сравнения для сортировки по дате
    bool operator<(const ProductArrival& other) const {
        return date < other.date; // Простое строковое сравнение работает для формата ГГГГ.ММ.ДД
    }
};

// =============================================
// Класс-парсер для разбора входных строк
// =============================================
class Parser {
private:
    string input;
    size_t pos;

    // Пропуск пробелов
    void skipSpaces() {
        while (pos < input.length() && input[pos] == ' ') {
            pos++;
        }
    }

    // Парсинг строки в кавычках с использованием regex
    string parseString() {
        regex stringRegex(R"(\s*"([^"]*)"\s*)");
        smatch match;
        
        if (regex_search(input.begin() + pos, input.end(), match, stringRegex)) {
            pos += match.position() + match.length();
            return match[1].str();
        }
        return "";
    }

    // Парсинг даты в формате ГГГГ.ММ.ДД с использованием regex
    string parseDate() {
        regex dateRegex(R"(\s*(\d{4}\.\d{2}\.\d{2})\s*)");
        smatch match;
        
        if (regex_search(input.begin() + pos, input.end(), match, dateRegex)) {
            pos += match.position() + match.length();
            return match[1].str();
        }
        return "";
    }

    // Парсинг целого числа с использованием regex
    int parseInteger() {
        regex intRegex(R"(\s*(\d+)\s*)");
        smatch match;
        
        if (regex_search(input.begin() + pos, input.end(), match, intRegex)) {
            pos += match.position() + match.length();
            return stoi(match[1].str());
        }
        return 0;
    }

    // Парсинг дробного числа (для цены) с использованием regex
    double parseDouble() {
        regex doubleRegex(R"(\s*(\d+\.?\d*)\s*)");
        smatch match;
        
        if (regex_search(input.begin() + pos, input.end(), match, doubleRegex)) {
            pos += match.position() + match.length();
            return stod(match[1].str());
        }
        return 0.0;
    }

public:
    Parser(const string& inputStr) : input(inputStr), pos(0) {}

    // Основной метод парсинга строки поступления товара
    ProductArrival parseProductArrival() {
        skipSpaces();

        // Парсинг даты
        string date = parseDate();
        if (date.empty()) {
            // Если дата не найдена, пытаемся найти в другом месте
            regex searchDateRegex(R"((\d{4}\.\d{2}\.\d{2}))");
            smatch match;
            if (regex_search(input, match, searchDateRegex)) {
                date = match[1].str();
            }
        }

        skipSpaces();

        // Парсинг названия товара
        string productName = parseString();

        skipSpaces();

        // Парсинг количества
        int quantity = parseInteger();

        skipSpaces();

        // Парсинг цены (если есть)
        double price = parseDouble();

        return ProductArrival(date, productName, quantity, price);
    }
};

// =============================================
// Функции для работы с вектором товаров
// =============================================

// Функция сортировки по дате (по возрастанию)
void sortByDate(vector<ProductArrival>& products) {
    sort(products.begin(), products.end(), 
         [](const ProductArrival& a, const ProductArrival& b) {
             return a.getDate() < b.getDate();
         });
}

// Функция фильтрации по цене (возвращает товары с ценой больше указанной)
vector<ProductArrival> filterByPrice(const vector<ProductArrival>& products, double minPrice) {
    vector<ProductArrival> filtered;
    copy_if(products.begin(), products.end(), back_inserter(filtered),
            [minPrice](const ProductArrival& p) {
                return p.getPrice() > minPrice;
            });
    return filtered;
}

// Функция для создания вектора товаров из массива строк
vector<ProductArrival> createProductsVector(const vector<string>& inputStrings) {
    vector<ProductArrival> products;
    
    for (const auto& inputStr : inputStrings) {
        Parser parser(inputStr);
        products.push_back(parser.parseProductArrival());
    }
    
    return products;
}

// Функция для вывода всех товаров в векторе
void printProducts(const vector<ProductArrival>& products, const string& title = "Список товаров") {
    cout << "\n=== " << title << " ===" << endl;
    cout << "Количество товаров: " << products.size() << endl;
    cout << "======================================" << endl;
    
    for (size_t i = 0; i < products.size(); i++) {
        cout << "\nТовар #" << (i + 1) << ":" << endl;
        products[i].print();
    }
    cout << endl;
}

// =============================================
// Основная функция
// =============================================
int main() {
    setlocale(LC_ALL, "ru");

    // Тестовые данные с ценами
    vector<string> testCases = {
        "2024.03.15 \"Ноутбук Lenovo\" 25 85000.50",
        "2023.12.01 \"Смартфон Samsung\" 100 45000.00",
        "2024.01.20 \"Наушники беспроводные\" 50 12000.75",
        "2024.05.10 \"Мышь компьютерная\" 30 2500.00",
        "2023.11.30 \"Клавиатура механическая\" 75 8500.50"
    };

    cout << "======================================" << endl;
    cout << "ПРОГРАММА УЧЕТА ПОСТУПЛЕНИЯ ТОВАРОВ" << endl;
    cout << "======================================" << endl;

    // 1. Создание вектора товаров
    vector<ProductArrival> products = createProductsVector(testCases);
    printProducts(products, "Исходный список товаров");

    // 2. Сортировка по дате
    cout << "\n\n=== СОРТИРОВКА ПО ДАТЕ ===" << endl;
    sortByDate(products);
    printProducts(products, "Товары, отсортированные по дате");

    // 3. Фильтрация по цене
    cout << "\n\n=== ФИЛЬТРАЦИЯ ПО ЦЕНЕ ===" << endl;
    double filterPrice;
    cout << "Введите минимальную цену для фильтрации: ";
    cin >> filterPrice;
    cin.ignore(); // Очистка буфера

    vector<ProductArrival> expensiveProducts = filterByPrice(products, filterPrice);
    printProducts(expensiveProducts, "Товары с ценой выше " + to_string(filterPrice));

    // 4. Ввод пользовательских данных
    cout << "\n\n=== ВВОД НОВОГО ТОВАРА ===" << endl;
    cout << "Введите данные в формате: гггг.мм.дд \"Название товара\" количество цена" << endl;
    cout << "Пример: 2024.05.15 \"Монитор\" 12 35000.00" << endl;
    cout << "> ";

    string userInput;
    getline(cin, userInput);

    if (!userInput.empty()) {
        Parser userParser(userInput);
        ProductArrival userArrival = userParser.parseProductArrival();
        
        // Добавление в вектор
        products.push_back(userArrival);
        
        cout << "\nНовый товар добавлен!" << endl;
        userArrival.print();
        
        // Повторная сортировка
        sortByDate(products);
        printProducts(products, "Обновленный список товаров (с сортировкой)");
    }

    // 5. Статистика
    cout << "\n\n=== СТАТИСТИКА ===" << endl;
    cout << "Общее количество товаров в базе: " << products.size() << endl;
    
    if (!products.empty()) {
        // Находим самый дорогой и самый дешевый товар
        auto maxPriceItem = max_element(products.begin(), products.end(),
            [](const ProductArrival& a, const ProductArrival& b) {
                return a.getPrice() < b.getPrice();
            });
        
        auto minPriceItem = min_element(products.begin(), products.end(),
            [](const ProductArrival& a, const ProductArrival& b) {
                return a.getPrice() < b.getPrice();
            });
        
        cout << "Самый дорогой товар: " << maxPriceItem->getProductName() 
             << " (" << maxPriceItem->getPrice() << " руб.)" << endl;
        cout << "Самый дешевый товар: " << minPriceItem->getProductName() 
             << " (" << minPriceItem->getPrice() << " руб.)" << endl;
    }

    cout << "\n======================================" << endl;
    cout << "ПРОГРАММА ЗАВЕРШИЛА РАБОТУ" << endl;
    cout << "======================================" << endl;

    return 0;
}
