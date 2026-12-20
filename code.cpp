//This project is a simple mall management system that allows users to manage shops, generate bills, and view mall information. It uses arrays to store shop and bill data, and provides functions for adding, displaying, searching, updating, and deleting shops, as well as generating bills and viewing a shop directory. The program also includes file handling to save and load data from text files.
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;
// CONSTANTS
const int MAX = 50;

// SHOP ARRAYS
int sID[MAX], sFloor[MAX], sc = 0;
string sName[MAX], sCategory[MAX];
double sRent[MAX];

// BILL ARRAYS
int bID[MAX], bShop[MAX], bc = 0;
double bSubtotal[MAX], bDiscount[MAX], bFinal[MAX];


// ID GENERATORS
int nextShop = 1001, nextBill = 1001;

// BASIC FUNCTIONS
void line() {
    cout << "----------------------------------------\n";
}
// Prints a formatted section header with dashed lines above and below 
void heading(string title) {
    cout << "\n";
    line();
    cout << "       " << title << "\n";
    line();
}
// INPUT VALIDATION FUNCTIONS
// Safely reads an integer; prevents the program from crashing if the user types letters
int getInt(string msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Enter a valid number: ";
    }
    cin.ignore(10000, '\n');
    return x;
}
double getDouble(string msg) {
    double x;
    cout << msg;
    while (!(cin >> x) || x < 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Enter a valid amount: ";
    }
    cin.ignore(10000, '\n');
    return x;
}

string getString(string msg) {
    string x;
    cout << msg;
    getline(cin, x);
    return x;
}
// RECURSIVE SEARCH USING POINTERS
int findShop(int *a, int n, int id, int i = 0) {
    if (i == n) return -1;
    if (*(a + i) == id) return i;
    return findShop(a, n, id, i + 1);
}

// FILE HANDLING
void saveData() {
    ofstream f;
//file for shops
    f.open("shops.txt");
    for (int i = 0; i < sc; i++)
        f << sID[i] << "|" << sName[i] << "|"
          << sCategory[i] << "|" << sFloor[i] << "|"
          << sRent[i] << "\n";
    f.close();
//file for bills
    f.open("bills.txt");
    for (int i = 0; i < bc; i++)
        f << bID[i] << "|"
          << bShop[i] << "|" << bSubtotal[i] << "|"
          << bDiscount[i] << "|" << bFinal[i] << "\n";
    f.close();
}

void loadData() {
    string row, temp;

    ifstream f("shops.txt");
    while (getline(f, row) && sc < MAX) {
        stringstream ss(row);
        getline(ss, temp, '|'); sID[sc] = stoi(temp);
        getline(ss, sName[sc], '|');
        getline(ss, sCategory[sc], '|');
        getline(ss, temp, '|'); sFloor[sc] = stoi(temp);
        getline(ss, temp); sRent[sc] = stod(temp);

        if (sID[sc] >= nextShop)
            nextShop = sID[sc] + 1;

        sc++;
    }
    f.close();

    f.open("bills.txt");
    while (getline(f, row) && bc < MAX) {
        stringstream ss(row);
        getline(ss, temp, '|'); bID[bc] = stoi(temp);
        getline(ss, temp, '|'); bShop[bc] = stoi(temp);
        getline(ss, temp, '|'); bSubtotal[bc] = stod(temp);
        getline(ss, temp, '|'); bDiscount[bc] = stod(temp);
        getline(ss, temp); bFinal[bc] = stod(temp);

        if (bID[bc] >= nextBill)
            nextBill = bID[bc] + 1;

        bc++;
    }
    f.close();
}
// MALL INFORMATION
//location and working hours of the mall
void mallInfo() {
    heading("MALL INFORMATION");
    cout << "Mall: Smart Shopping Mall\n";
    cout << "Location: Topi, Pakistan\n";
    cout << "Opening Hours: 10 AM - 10 PM\n";
    cout << "Floors: 3\n";
    cout << "Registered Shops: " << sc << "\n";
}

// SHOP MANAGEMENT
void addShop() {
    if (sc == MAX) {
        cout << "Shop storage full.\n";
        return;
    }

    sID[sc] = nextShop++;
    cout << "Shop ID: " << sID[sc] << "\n";
    sName[sc] = getString("Shop Name: ");
    sCategory[sc] = getString("Category: ");
    sFloor[sc] = getInt("Floor: ");
    sRent[sc] = getDouble("Monthly Rent: ");

    sc++;
    saveData();
    cout << "Shop added.\n";
}

void displayShops() {
    heading("SHOP LIST");

    for (int i = 0; i < sc; i++)
        cout << sID[i] << " | " << sName[i] << " | "
             << sCategory[i] << " | Floor " << sFloor[i]
             << " | Rent " << sRent[i] << "\n";
}

void searchShop() {
    int id = getInt("Enter Shop ID: ");
    int i = findShop(sID, sc, id);

    if (i == -1)
        cout << "Shop not found.\n";
    else
        cout << sID[i] << " | " << sName[i]
             << " | " << sCategory[i] << " | "
             << sFloor[i] << " | " << sRent[i] << "\n";
}

void updateShop() {
    int id = getInt("Enter Shop ID: ");
    int i = findShop(sID, sc, id);

    if (i == -1) {
        cout << "Shop not found.\n";
        return;
    }

    sName[i] = getString("New Name: ");
    sCategory[i] = getString("New Category: ");
    sFloor[i] = getInt("New Floor: ");
    sRent[i] = getDouble("New Rent: ");

    saveData();
    cout << "Shop updated.\n";
}

void deleteShop() {
    int id = getInt("Enter Shop ID: ");
    int i = findShop(sID, sc, id);

    if (i == -1) {
        cout << "Shop not found.\n";
        return;
    }

    for (int j = i; j < sc - 1; j++) {
        sID[j] = sID[j + 1];
        sName[j] = sName[j + 1];
        sCategory[j] = sCategory[j + 1];
        sFloor[j] = sFloor[j + 1];
        sRent[j] = sRent[j + 1];
    }

    sc--;
    saveData();
    cout << "Shop deleted.\n";
}
void shopMenu() {
    int ch;

    do {
        heading("SHOP MANAGEMENT");
        cout << "1. Add Shop\n2. Display Shops\n";
        cout << "3. Search Shop\n4. Update Shop\n";
        cout << "5. Delete Shop\n0. Back\n";

        ch = getInt("Choice: ");

        switch (ch) {
            case 1: addShop(); break;
            case 2: displayShops(); break;
            case 3: searchShop(); break;
            case 4: updateShop(); break;
            case 5: deleteShop(); break;
        }

    } while (ch != 0);
}

// BILLING SYSTEM
void billing() {
    if (bc == MAX || sc == 0) {
        cout << "Register a shop first.\n";
        return;
    }

    int sid = getInt("Shop ID: ");
    int si = findShop(sID, sc, sid);

    if (si == -1) {
        cout << "Shop not found.\n";
        return;
    }

    int n = getInt("Number of Products: ");

    if (n <= 0 || n > 50) return;

    double subtotal = 0;

    for (int i = 0; i < n; i++) {
        string name = getString("Product Name: ");
        double price = getDouble("Price: ");
        int qty = getInt("Quantity: ");

        if (qty <= 0) {
            cout << "Invalid quantity.\n";
            i--;
            continue;
        }

        cout << name << " Total: Rs. " << price * qty << "\n";
        subtotal += price * qty;
    }

    double discount = 0;

    if (subtotal >= 10000)
        discount = subtotal * 0.10;
    else if (subtotal >= 5000)
        discount = subtotal * 0.05;

    bID[bc] = nextBill++;
    bShop[bc] = sid;
    bSubtotal[bc] = subtotal;
    bDiscount[bc] = discount;
    bFinal[bc] = subtotal - discount;

    bc++;
    saveData();

    heading("BILL RECEIPT");
    cout << fixed << setprecision(2);
    cout << "Bill ID: " << bID[bc - 1] << "\n";
    cout << "Shop: " << sName[si] << "\n";
    cout << "Subtotal: Rs. " << subtotal << "\n";
    cout << "Discount: Rs. " << discount << "\n";
    cout << "Final Amount: Rs. " << subtotal - discount << "\n";
}
// SHOP DIRECTORY
void directory() {
    int floor = getInt("Floor (0 for all): ");
    bool found = false;

    for (int i = 0; i < sc; i++) {
        if (floor == 0 || sFloor[i] == floor) {
            cout << sID[i] << " | " << sName[i]
                 << " | " << sCategory[i]
                 << " | Floor " << sFloor[i] << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No shops found.\n";
}
// ADMIN DASHBOARD
void dashboard() {
    double sales = 0;

    for (int i = 0; i < bc; i++)
        sales += bFinal[i];

    heading("ADMIN DASHBOARD");
//displaying total shops, total bills, and sales revenue this tell the current status of the mall
    cout << "Total Shops: " << sc << "\n";
    cout << "Total Bills: " << bc << "\n";
    cout << "Sales Revenue: Rs. " << sales << "\n";
}
// ADMIN MENU
void adminMenu() {
    int ch;

    do {
        heading("ADMIN PANEL");

        cout << "1. Mall Information\n";
        cout << "2. Shop Management\n";
        cout << "3. Billing System\n";
        cout << "4. Shop Directory\n";
        cout << "5. Admin Dashboard\n";
        cout << "6. Sales Report\n";
        cout << "7. Save Records\n";
        cout << "8. Logout\n";
        ch = getInt("Choice: ");

        switch (ch) {
            case 1: mallInfo(); break;
            case 2: shopMenu(); break;
            case 3: billing(); break;
            case 4: directory(); break;
            case 5: dashboard(); break;
            case 6: {
                heading("SALES REPORT");
                if (bc == 0) {
                    cout << "No bills found.\n";
                    break;
                }
                double totalSales = 0;
                double totalDiscounts = 0;
                for (int i = 0; i < bc; i++) {
                    int shopIndex = findShop(sID, sc, bShop[i]);
                    cout << "Bill " << bID[i]
                         << " | Shop: "
                         << (shopIndex == -1 ? "Deleted Shop" : sName[shopIndex])
                         << " | Subtotal: Rs. " << fixed << setprecision(2) << bSubtotal[i]
                         << " | Discount: Rs. " << bDiscount[i]
                         << " | Final: Rs. " << bFinal[i] << "\n";
                    totalSales += bFinal[i];
                    totalDiscounts += bDiscount[i];
                }
                cout << "Total Bills: " << bc << "\n";
                cout << "Total Discounts: Rs. " << totalDiscounts << "\n";
                cout << "Total Sales: Rs. " << totalSales << "\n";
                break;
            }
            case 7:
                saveData();
                cout << "Records saved.\n";
                break;
            case 8:
                cout << "Logged out.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (ch != 8);
}

bool adminLogin() {
    string user = getString("Username: ");
    string pass = getString("Password: ");

    if (user == "admin" && pass == "admin123") {
        cout << "Login successful.\n";
        return true;
    }

    cout << "Incorrect login.\n";
    return false;
}

int main() {
    loadData();

    int ch;
    do {
        heading("SMART SHOPPING MALL");
        cout << "1. Admin Login\n";
        cout << "0. Exit\n";
        ch = getInt("Choice: ");

        if (ch == 1) {
            if (adminLogin()) {
                adminMenu();
            }
        } else if (ch != 0) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);

    saveData();
    cout << "Goodbye.\n";
    return 0;
}
