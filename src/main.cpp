#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "fstream"

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};
vector<menuItemType> menuItems;

bool getData() {
    ifstream fs("meniu.txt");

    if(!fs.is_open()) {
        cout << "Nepavyko atidaryti failo!!!";
        return false;
    }

    menuItemType item;

    // Patiekalo pavadinimas,Kaina (EUR)
    getline(fs, item.menuItem);

    cout << item.menuItem << endl;
}

int main () {
    bool success = getData();
    if (!success) return -1;

    return 0;
}
