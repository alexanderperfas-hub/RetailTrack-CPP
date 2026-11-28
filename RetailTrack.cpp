/*
 * RetailTrack - Retail and Business Management System
 * Topic: Retail and Business Management
 * Authors: Perfas & Genon
 *
 * Arrays used:
 *   1D arrays (parallel): code[], name[], price[], stock[]
 *       -> store product information
 *   1D array: dayNames[]
 *       -> labels for the days of the week
 *   2D arrays: unitsSold[product][day], revenue[product][day]
 *       -> store the weekly sales record of every product
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

const int MAX_PRODUCTS = 50;
const int DAYS = 7;
const int LOW_STOCK = 10;

// ---------- 1D ARRAYS (product information) ----------
string code[MAX_PRODUCTS];
string name[MAX_PRODUCTS];
double price[MAX_PRODUCTS];
int    stock[MAX_PRODUCTS];

// ---------- 1D ARRAY (labels) ----------
const string dayNames[DAYS] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

// ---------- 2D ARRAYS (weekly sales: rows = products, columns = days) ----------
int    unitsSold[MAX_PRODUCTS][DAYS];
double revenue[MAX_PRODUCTS][DAYS];

int productCount = 0; // number of products currently stored

// ---------- helper functions ----------
string toLower(string s) {
    for (size_t i = 0; i < s.length(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

int readInt(const string &prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input. Enter a number from " << minVal << " to " << maxVal << ".\n";
    }
}

double readDouble(const string &prompt, double minVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input. Enter a number of at least " << minVal << ".\n";
    }
}

int findByCode(const string &c) {
    string target = toLower(c);
    for (int i = 0; i < productCount; i++)
        if (toLower(code[i]) == target) return i;
    return -1;
}

void printHeader() {
    cout << left << setw(5) << "No." << setw(10) << "Code" << setw(22) << "Product"
         << right << setw(10) << "Price" << setw(8) << "Stock" << "\n";
    cout << string(55, '-') << "\n";
}

void printRow(int i) {
    cout << left << setw(5) << (i + 1) << setw(10) << code[i] << setw(22) << name[i]
         << right << setw(10) << fixed << setprecision(2) << price[i]
         << setw(8) << stock[i];
    if (stock[i] <= LOW_STOCK) cout << "  <- LOW";
    cout << "\n";
}

// ---------- 1. ADD PRODUCT ----------
void addProduct() {
    cout << "\n--- ADD PRODUCT ---\n";
    if (productCount >= MAX_PRODUCTS) {
        cout << "Inventory is full.\n";
        return;
    }
    string c;
    cout << "Product code: ";
    getline(cin, c);
    if (c.empty()) { cout << "Code cannot be empty.\n"; return; }
    if (findByCode(c) != -1) { cout << "That code already exists.\n"; return; }

    code[productCount] = c;
    cout << "Product name: ";
    getline(cin, name[productCount]);
    price[productCount] = readDouble("Price (PHP): ", 0.01);
    stock[productCount] = readInt("Initial stock: ", 0, 100000);

    for (int d = 0; d < DAYS; d++) {      // start the sales record at zero
        unitsSold[productCount][d] = 0;
        revenue[productCount][d] = 0.0;
    }
    productCount++;
    cout << "Product added successfully.\n";
}

// ---------- 2. VIEW PRODUCTS ----------
void viewProducts() {
    cout << "\n--- PRODUCT LIST ---\n";
    if (productCount == 0) { cout << "No products yet.\n"; return; }
    printHeader();
    for (int i = 0; i < productCount; i++) printRow(i);
}

// ---------- 3. SEARCH PRODUCT ----------
void searchProduct() {
    cout << "\n--- SEARCH PRODUCT ---\n";
    if (productCount == 0) { cout << "No products yet.\n"; return; }
    string key;
    cout << "Enter code or part of the name: ";
    getline(cin, key);
    key = toLower(key);

    bool found = false;
    for (int i = 0; i < productCount; i++) {
        if (toLower(code[i]) == key || toLower(name[i]).find(key) != string::npos) {
            if (!found) printHeader();
            printRow(i);

            int totalUnits = 0;
            double totalRev = 0;
            for (int d = 0; d < DAYS; d++) {
                totalUnits += unitsSold[i][d];
                totalRev += revenue[i][d];
            }
            cout << "     Weekly sales: " << totalUnits << " unit(s), PHP "
                 << fixed << setprecision(2) << totalRev << "\n";
            found = true;
        }
    }
    if (!found) cout << "No matching product found.\n";
}

// ---------- 4. UPDATE PRODUCT ----------
void updateProduct() {
    cout << "\n--- UPDATE PRODUCT ---\n";
    if (productCount == 0) { cout << "No products yet.\n"; return; }
    string c;
    cout << "Enter product code: ";
    getline(cin, c);
    int i = findByCode(c);
    if (i == -1) { cout << "Product not found.\n"; return; }

    cout << "Updating: " << name[i] << "\n";
    cout << "1. Change name\n2. Change price\n3. Restock (add stock)\n";
    int ch = readInt("Choice: ", 1, 3);
    if (ch == 1) {
        cout << "New name: ";
        getline(cin, name[i]);
    } else if (ch == 2) {
        price[i] = readDouble("New price (PHP): ", 0.01);
    } else {
        int add = readInt("Quantity to add: ", 1, 100000);
        stock[i] += add;
    }
    cout << "Product updated.\n";
}

// ---------- 5. DELETE PRODUCT ----------
void deleteProduct() {
    cout << "\n--- DELETE PRODUCT ---\n";
    if (productCount == 0) { cout << "No products yet.\n"; return; }
    string c;
    cout << "Enter product code: ";
    getline(cin, c);
    int i = findByCode(c);
    if (i == -1) { cout << "Product not found.\n"; return; }

    cout << "Delete " << name[i] << "? (1 = Yes, 2 = No): ";
    int ok = readInt("", 1, 2);
    if (ok != 1) { cout << "Cancelled.\n"; return; }

    // shift every array (1D and 2D) one position up
    for (int k = i; k < productCount - 1; k++) {
        code[k] = code[k + 1];
        name[k] = name[k + 1];
        price[k] = price[k + 1];
        stock[k] = stock[k + 1];
        for (int d = 0; d < DAYS; d++) {
            unitsSold[k][d] = unitsSold[k + 1][d];
            revenue[k][d] = revenue[k + 1][d];
        }
    }
    productCount--;
    cout << "Product deleted.\n";
}

// ---------- 6. RECORD SALE ----------
void recordSale() {
    cout << "\n--- RECORD SALE ---\n";
    if (productCount == 0) { cout << "No products yet.\n"; return; }
    string c;
    cout << "Enter product code: ";
    getline(cin, c);
    int i = findByCode(c);
    if (i == -1) { cout << "Product not found.\n"; return; }

    cout << "Product: " << name[i] << " | Price: PHP " << fixed << setprecision(2)
         << price[i] << " | Stock: " << stock[i] << "\n";
    if (stock[i] == 0) { cout << "Out of stock.\n"; return; }

    cout << "Day: ";
    for (int d = 0; d < DAYS; d++) cout << (d + 1) << "=" << dayNames[d] << " ";
    cout << "\n";
    int day = readInt("Select day (1-7): ", 1, DAYS) - 1;
    int qty = readInt("Quantity sold: ", 1, stock[i]);

    double total = qty * price[i];
    double discount = 0.0;
    if (qty >= 10) discount = total * 0.10;       // bulk discount: 10% off for 10+ items
    double finalTotal = total - discount;

    stock[i] -= qty;
    unitsSold[i][day] += qty;
    revenue[i][day] += finalTotal;

    cout << "\n   ----- RECEIPT -----\n";
    cout << "   Item     : " << name[i] << "\n";
    cout << "   Qty      : " << qty << " x " << price[i] << "\n";
    cout << "   Subtotal : PHP " << total << "\n";
    cout << "   Discount : PHP " << discount << (qty >= 10 ? "  (10% bulk)" : "") << "\n";
    cout << "   TOTAL    : PHP " << finalTotal << "\n";
    cout << "   Remaining stock: " << stock[i] << "\n";

    double pay = readDouble("   Cash received: PHP ", finalTotal);
    cout << "   Change   : PHP " << (pay - finalTotal) << "\n";
}

// ---------- 7. DISPLAY SUMMARY ----------
void displaySummary() {
    cout << "\n=========== BUSINESS SUMMARY ===========\n";
    if (productCount == 0) { cout << "No products yet.\n"; return; }

    // --- weekly units sold table (2D array) ---
    cout << "\nUnits sold per product per day:\n";
    cout << left << setw(18) << "Product";
    for (int d = 0; d < DAYS; d++) cout << right << setw(5) << dayNames[d];
    cout << right << setw(8) << "Total" << "\n";
    cout << string(18 + DAYS * 5 + 8, '-') << "\n";

    int dayUnits[DAYS] = {0};          // 1D array: column totals
    double dayRevenue[DAYS] = {0};     // 1D array: column totals
    int grandUnits = 0;
    double grandRevenue = 0, inventoryValue = 0;
    int best = 0, bestUnits = -1;

    for (int i = 0; i < productCount; i++) {
        int rowUnits = 0;
        cout << left << setw(18) << name[i].substr(0, 17);
        for (int d = 0; d < DAYS; d++) {
            cout << right << setw(5) << unitsSold[i][d];
            rowUnits += unitsSold[i][d];
            dayUnits[d] += unitsSold[i][d];
            dayRevenue[d] += revenue[i][d];
            grandRevenue += revenue[i][d];
        }
        cout << right << setw(8) << rowUnits << "\n";
        grandUnits += rowUnits;
        inventoryValue += stock[i] * price[i];
        if (rowUnits > bestUnits) { bestUnits = rowUnits; best = i; }
    }

    cout << string(18 + DAYS * 5 + 8, '-') << "\n";
    cout << left << setw(18) << "Total";
    for (int d = 0; d < DAYS; d++) cout << right << setw(5) << dayUnits[d];
    cout << right << setw(8) << grandUnits << "\n";

    // --- revenue per day ---
    cout << "\nRevenue per day (PHP):\n";
    int bestDay = 0;
    for (int d = 0; d < DAYS; d++) {
        cout << "  " << dayNames[d] << ": " << fixed << setprecision(2) << dayRevenue[d] << "\n";
        if (dayRevenue[d] > dayRevenue[bestDay]) bestDay = d;
    }

    cout << "\nTotal products        : " << productCount;
    cout << "\nTotal units sold      : " << grandUnits;
    cout << "\nTotal revenue         : PHP " << grandRevenue;
    cout << "\nAverage daily revenue : PHP " << grandRevenue / DAYS;
    cout << "\nInventory value       : PHP " << inventoryValue;
    if (bestUnits > 0) {
        cout << "\nBest-selling product  : " << name[best] << " (" << bestUnits << " units)";
        cout << "\nBusiest day           : " << dayNames[bestDay];
    }

    cout << "\n\nLow-stock alert (" << LOW_STOCK << " or fewer):\n";
    bool anyLow = false;
    for (int i = 0; i < productCount; i++) {
        if (stock[i] <= LOW_STOCK) {
            cout << "  - " << name[i] << " (" << stock[i] << " left)\n";
            anyLow = true;
        }
    }
    if (!anyLow) cout << "  None. All products are well stocked.\n";
}

// ---------- MAIN ----------
int main() {
    int choice;
    do {
        cout << "\n==================================\n";
        cout << "   RETAIL & BUSINESS MANAGEMENT\n";
        cout << "==================================\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Search Product\n";
        cout << "4. Update Product\n";
        cout << "5. Delete Product\n";
        cout << "6. Record Sale\n";
        cout << "7. Display Summary\n";
        cout << "8. Exit\n";
        cout << "==================================\n";
        choice = readInt("Enter your choice: ", 1, 8);

        switch (choice) {
            case 1: addProduct();     break;
            case 2: viewProducts();   break;
            case 3: searchProduct();  break;
            case 4: updateProduct();  break;
            case 5: deleteProduct();  break;
            case 6: recordSale();     break;
            case 7: displaySummary(); break;
            case 8: cout << "\nThank you for using RetailTrack. Goodbye!\n"; break;
        }
    } while (choice != 8);

    return 0;
}
