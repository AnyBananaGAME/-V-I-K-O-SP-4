#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <fstream>

using namespace std;

struct menuItemType {
  string menuItem;
  double menuPrice;
};
vector<menuItemType> menuItems;

bool getData() {
  ifstream fs("menu.txt");

  if (!fs.is_open()) {
    cout << "Nepavyko atidaryti failo!!!";
    return false;
  }

  menuItemType item;

  // Patiekalo pavadinimas,Kaina (EUR)
  getline(fs, item.menuItem);

  // cout << item.menuItem << endl;

  while (getline(fs, item.menuItem, ',') && fs >> item.menuPrice) {
    fs.ignore(10000, '\n');
    menuItems.push_back(item);

    // cout << item.menuItem << " " << item.menuPrice << endl;
  }

  fs.close();

  return true;
}

void showMenu() {
  cout << "Pusryciu meniu" << endl;

  for (int i = 0; i < menuItems.size(); i++) {
    cout << i + 1 << ". " << menuItems[i].menuItem << " - " << fixed
         << setprecision(2) << menuItems[i].menuPrice << " EUR" << endl;
  }

  cout << "0. Baigti uzsakyma" << endl;
}

int main() {
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);

  bool success = getData();
  if (!success) return -1;

  if (menuItems.empty()) {
    cout << "Atsiprašome! Bet meniu yra tuščias!";
    return 1;
  }

  showMenu();

  return 0;
}
