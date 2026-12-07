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

void writeCheck(ostream& out, const vector<int>& quantities) {
  double total = 0;

  out << fixed << setprecision(2);
  out << "Sveiki atvykę į restoraną „Tipo Maistas“!" << endl <<  endl;

  for (int i = 0; i < menuItems.size(); i++) {
    if (quantities[i] == 0) continue;

    double price = menuItems[i].menuPrice * quantities[i];
    total += price;

    out << quantities[i] << " "
        << menuItems[i].menuItem << " - "
        << price << " EUR" << endl;
  }

  double tax = total * 0.21;

  out << endl;
  out << "Tarpinė suma: " << total << " EUR" << endl;
  out << "Mokesčiai (21%): " << tax << " EUR" << endl;
  out << "Galutinė suma: " << total + tax << " EUR" << endl;
}

void printCheck(const vector<int>& quantities) {
  writeCheck(cout, quantities);

  ofstream fs("receipt.txt");

  if (!fs.is_open()) {
    cout << "Nepavyko išsaugoti sąskaitos!" << endl;
    return;
  }

  writeCheck(fs, quantities);
  fs.close();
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
  vector<int> quantities(menuItems.size(), 0);

  while (true) {
    int choice;
    int quantity;

    cout << "Pasirinkite patiekala: ";

    if (!(cin >> choice)) {
      if (cin.eof()) return 0;

      cin.clear();
      cin.ignore(9999999, '\n');
      cout << "Iveskite skaiciu!" << endl;
      continue;
    }

    if (choice == 0) break;

    if (choice < 1 || choice > menuItems.size()) {
      cout << "Atsiprašome bet tokio patiekalo nėra! Pasirinkite nuo 0-" << menuItems.size() << endl;
      continue;
    }

    while (true) {
      cout << "Iveskite porciju skaiciu: ";

      if (cin >> quantity && quantity > 0) break;
      if (cin.eof()) return 0;

      cin.clear();
      cin.ignore(999999999, '\n');

      cout << "Porciju skaicius turi buti bent 1!" << endl;
    }

    // 1 - 1 kad index butu 0
    quantities[choice - 1] += quantity;
  }
  printCheck(quantities);

  return 0;
}
