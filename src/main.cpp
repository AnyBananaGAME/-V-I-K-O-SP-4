#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <fstream>
#include <algorithm>

using namespace std;

struct menuItemType {
  string menuItem;
  double menuPrice;
};
vector<menuItemType> menuItems;

size_t characterCount(const string& text) {
  size_t count = 0;
  for (unsigned char byte : text) {
    if ((byte & 0xC0) != 0x80) ++count;
  }
  return count;
}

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
  size_t nameWidth = 0;
  for (const auto& item : menuItems) {
    nameWidth = max(nameWidth, characterCount(item.menuItem));
  }

  cout << "Pusryciu meniu" << endl;

  for (size_t i = 0; i < menuItems.size(); ++i) {
    const auto& item = menuItems[i];
    cout << left << setw(4) << to_string(i + 1) + ". "
         << item.menuItem << string(nameWidth - characterCount(item.menuItem), ' ')
         << "  " << right << setw(5) << fixed << setprecision(2)
         << item.menuPrice << " EUR" << endl;
  }

  cout << "0. Baigti uzsakyma" << endl;
}

void writeCheck(ostream& out, const vector<int>& quantities) {
  double total = 0;
  size_t nameWidth = 0;
  for (const auto& item : menuItems) {
    nameWidth = max(nameWidth, characterCount(item.menuItem));
  }

  out << fixed << setprecision(2);
  out << "Sveiki atvykę į restoraną „Tipo Maistas“!" << endl <<  endl;

  for (size_t i = 0; i < menuItems.size(); ++i) {
    if (quantities[i] == 0) continue;

    double price = menuItems[i].menuPrice * quantities[i];
    total += price;

    out << left << setw(3) << quantities[i]
        << menuItems[i].menuItem
        << string(nameWidth - characterCount(menuItems[i].menuItem) + 2, ' ')
        << right << setw(7) << price << " EUR" << endl;
  }

  double tax = total * 0.21;

  out << endl;
  out << left << setw(nameWidth + 5) << "Tarpinė suma"
      << right << setw(7) << total << " EUR" << endl;
  out << left << setw(nameWidth + 5) << "Mokesčiai (21%)"
      << right << setw(7) << tax << " EUR" << endl;
  out << left << setw(nameWidth + 5) << "Galutinė suma"
      << right << setw(7) << total + tax << " EUR" << endl;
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
