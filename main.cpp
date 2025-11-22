#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

struct Product {
    std::string name;
    int quantity;
    double price;
};

// Функция записи результата в output.txt 
void logOutput(const std::string& text) {
    std::ofstream out("output.txt", std::ios::app);
    out << text << "\n";
    out.close();
}

// Чтение товаров из файла 
std::vector<Product> readProducts() {
    std::vector<Product> products;
    std::ifstream file("orders.txt");

    if (!file.is_open()) return products;

    char buffer[256];
    while (file.getline(buffer, sizeof(buffer))) {
        Product p;
        std::string line(buffer);
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);

        p.name = line.substr(0, p1);
        p.quantity = std::stoi(line.substr(p1 + 1, p2 - p1 - 1));
        p.price = std::stod(line.substr(p2 + 1));

        products.push_back(p);
    }

    return products;
}

// Сохранение товаров в файл после сортировки 
void writeProducts(const std::vector<Product>& products) {
    std::ofstream file("orders.txt");
    for (const auto& p : products) {
        file << p.name << "|" << p.quantity << "|" << p.price << "\n";
    }
}

// 1. Создание файла и ввод товаров
void createAndFill() {
    std::ofstream file("orders.txt");

    while (true) {
        std::string name;
        std::cout << "Enter product name (or empty string to exit): ";
        std::getline(std::cin, name);

        if (name.empty()) break;

        int quantity;
        double price;

        std::cout << "Quantity: ";
        std::cin >> quantity;
        std::cout << "Price per unit: ";
        std::cin >> price;
        std::cin.ignore();

        file << name << "|" << quantity << "|" << price << "\n";
        logOutput("Added product: " + name);
    }

    file.close();
}

// 2. Поиск товара
void searchProduct() {
    std::string target;
    std::cout << "Enter product name to search: ";
    std::getline(std::cin, target);

    auto products = readProducts();
    bool found = false;

    for (const auto& p : products) {
        if (p.name == target) {
            std::cout << "Found: " << p.name << " / " << p.quantity << " pcs / "
                      << p.price << " USD\n";
            logOutput("Found product: " + p.name);
            found = true;
        }
    }

    if (!found) {
        std::cout << "Product not found.\n";
        logOutput("Search: product '" + target + "' not found");
    }
}

// 3. Добавление нового товара
void addProduct() {
    std::ofstream file("orders.txt", std::ios::app);

    std::string name;
    int quantity;
    double price;

    std::cout << "Product name: ";
    std::getline(std::cin, name);
    std::cout << "Quantity: ";
    std::cin >> quantity;
    std::cout << "Price: ";
    std::cin >> price;
    std::cin.ignore();

    file << name << "|" << quantity << "|" << price << "\n";
    file.close();

    logOutput("Added new product: " + name);
}

// 4. Вывод товаров с ценой ниже X
void filterByPrice() {
    double maxPrice;
    std::cout << "Enter maximum price: ";
    std::cin >> maxPrice;
    std::cin.ignore();

    auto products = readProducts();

    logOutput("Products with price <= " + std::to_string(maxPrice) + ":");

    for (const auto& p : products) {
        if (p.price <= maxPrice) {
            std::cout << p.name << " / " << p.quantity << " pcs / "
                      << p.price << " USD\n";

            logOutput(p.name + " | " + std::to_string(p.quantity) +
                      " | " + std::to_string(p.price));
        }
    }
}

// 5. Сортировкае
void sortProducts() {
    auto products = readProducts();

    std::cout << "Sort by:\n1 - Name\n2 - Quantity\n3 - Price\n";
    int choice;
    std::cin >> choice;
    std::cin.ignore();

    if (choice == 1) {
        std::sort(products.begin(), products.end(),
                  [](const Product& a, const Product& b) {
                      return a.name < b.name;
                  });
        logOutput("Sorted by name");
    }
    else if (choice == 2) {
        std::sort(products.begin(), products.end(),
                  [](const Product& a, const Product& b) {
                      return a.quantity < b.quantity;
                  });
        logOutput("Sorted by quantity");
    }
    else if (choice == 3) {
        std::sort(products.begin(), products.end(),
                  [](const Product& a, const Product& b) {
                      return a.price < b.price;
                  });
        logOutput("Sorted by price");
    }

    writeProducts(products);
    std::cout << "Sorting completed.\n";
}

// Меню
int main() {
    while (true) {
        std::cout << "\n===== MENU =====\n";
        std::cout << "1 - Create file and add products\n";
        std::cout << "2 - Search product\n";
        std::cout << "3 - Add new product\n";
        std::cout << "4 - Show products by price\n";
        std::cout << "5 - Sort products\n";
        std::cout << "0 - Exit\n";
        std::cout << "Your choice: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1: createAndFill(); break;
            case 2: searchProduct(); break;
            case 3: addProduct(); break;
            case 4: filterByPrice(); break;
            case 5: sortProducts(); break;
            case 0: return 0;
            default: std::cout << "Invalid choice!\n";
        }
    }
}