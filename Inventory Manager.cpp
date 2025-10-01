//Andres Urrutia
//Inventory Manager is a program that helps keep track of inventory for a small business.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Item {
	string name;
	int quantity;
};

vector<Item> inventory;

void addItem() {
	Item item;
	cout << "Enter item name: ";
	cin >> ws;
	getline(cin, item.name);
	cout << "Enter quantity: ";
	cin >> item.quantity;
	inventory.push_back(item);
	cout << "Item added!" << endl;
}

void viewItems() {
	if (inventory.empty()) {
		cout << "Inventory is empty :(" << endl;
		return;
	}
	cout << "== Inventory List ==" << endl;
	for (size_t i = 0; i < inventory.size(); i++) {
		cout << i + 1 << ". " << inventory[i].name
		 << " - Quantity: " << inventory[i].quantity << endl;
	}
}

void saveToFile(const string& filename) {
	ofstream outFile(filename);
	for (const auto& item : inventory) {
		outFile << item.name << "," << item.quantity << endl;
	}
	outFile.close();
	cout << "Inventory saved!" << endl;
}

void loadFromFile(const string& filename) {
	ifstream inFile(filename);
	if (!inFile) {
		cout << "File not found. Starting fresh!" << endl;
		return;
	}
	inventory.clear();
	string line;
	while (getline(inFile, line)) {
		size_t commaPos = line.find(',');
		if (commaPos != string::npos) {
			Item item;
			item.name = line.substr(0, commaPos);
			item.quantity = stoi(line.substr(commaPos + 1));
			inventory.push_back(item);
		}
	}
	inFile.close();
	cout << "Inventory loaded from file!" << endl;
}

void deleteItem()  {
	if (inventory.empty()) {
		cout << "Inventory is already deleted :D (its empty)" << endl;
		return;
	}
	viewItems();
	int index;
	cout << "Enter the number of the item to delete: ";
	cin >> index;
	if (index < 1 || index > inventory.size()) {
		cout << "Invalid item number." << endl;
		return;
	}
	inventory.erase(inventory.begin() + (index - 1));
	cout << "Item deleted!" << endl;
}

int main() {
	string filename = "inventory.txt";
	loadFromFile(filename);

	int choice;
	do {
		cout << "== Inventory Manager Menu ==" << endl;
		cout << "1. add item" << endl;
		cout << "2. view items" << endl;
		cout << "3. save inventory" << endl;
		cout << "4. delete item" << endl;
		cout << "5. exit" << endl;
		cin >> choice;

		if (choice == 1) {
			addItem();
		}
		else if (choice == 2) {
			viewItems();
		}
		else if (choice == 3) {
			saveToFile(filename);
		}
		else if (choice == 4) {
			deleteItem();
		}
		else if (choice == 5) {
			saveToFile(filename);
			cout << "exiting..." << endl;
		}
		else
			cout << "Invalid choice. Try again." << endl;

	} while (choice != 5);
	return 0;
}