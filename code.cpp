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

void heading(string title) {
    cout << "\n";
    line();
    cout << "       " << title << "\n";
    line();
}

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