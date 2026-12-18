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