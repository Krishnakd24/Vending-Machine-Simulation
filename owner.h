#include<unordered_map>
#include<fstream>
#include<iostream>
#include<string>
#include<sstream>
#include "buyer.h"
using namespace std;

void Additems(){
    getproducts();
    string s = showallproductsowner();
    cout<<s;
    cout<<"(1) Add new product\n(2) Update Stock\n";
    int choice;
    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Please enter a number: ";
    }
    if (choice == 1){
        ofstream outfile("input.txt",ios :: app);
        if (!outfile) {
            throw runtime_error("Error: Could not open input.txt to add items.");
        }
        int id = products.size() + 1;
        cout<< " Enter name of product (no spaces or commas):\n";
        string name;
        cin>>name;
        if (name.find(',') != string::npos) {
            throw runtime_error("Error: Product name cannot contain commas.");
        }
        cout<< " Enter price\n";
        int price;
        while (!(cin >> price) || price < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid price. Enter a non-negative number: ";
        }
        cout<< " Enter stock\n";
        int stock;
        while (!(cin >> stock) || stock < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid stock. Enter a non-negative number: ";
        }
        string s = to_string(id) + "," + name + "," + to_string(price) + "," + to_string(stock) + "\n";
        outfile << s;
        outfile.close();
        cout << "New product added successfully!\n";
    }
    if (choice == 2){
        cout<< " Enter id\n";
        int id;
        while (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid ID. Enter a number: ";
        }
        ifstream file("input.txt");
        if (!file) {
            throw runtime_error("Error: Could not open input.txt.");
        }
        ofstream ofile("temp.txt");
        if (!ofile) {
            file.close();
            throw runtime_error("Error: Could not open temp.txt.");
        }
        string line;
        bool found = false;
        while(getline(file,line)){
            if (line.empty()) continue;
            stringstream ss(line);
            string item_id, item_name, item_price, item_stock;
            if (getline(ss, item_id, ',') &&
                getline(ss, item_name, ',') &&
                getline(ss, item_price, ',') &&
                getline(ss, item_stock, ',')) {
                int cid = stoi(item_id);
                if(cid == id){
                    found = true;
                    cout<<" Enter additional stock amount:\n";
                    int stock;
                    while (!(cin >> stock) || stock < 0) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid stock quantity. Enter a non-negative number: ";
                    }
                    int new_stock = stoi(item_stock) + stock;
                    ofile << item_id << "," << item_name << "," << item_price << "," << new_stock << "\n";
                }
                else{
                    ofile << line << "\n";
                }
            }
        }
        file.close();
        ofile.close();
        remove("input.txt");
        rename("temp.txt" , "input.txt");
        if (found) {
            cout << "Stock updated successfully!\n";
        } else {
            cout << "Product ID " << id << " not found!\n";
        }
    } 
}

void seeprofit(){
    ifstream ifile("profit.txt");
    if (!ifile) {
        cout << "Total profit is Rs. 0 (profit.txt not found)\n";
        return;
    }
    string line;
    int total_profit = 0;
    while (getline(ifile, line)) {
        size_t pos = line.find("Total Price = Rs. ");
        if (pos != string::npos) {
            string val_str = line.substr(pos + 18);
            try {
                total_profit += stoi(val_str);
            } catch (...) {
                // skip corrupted entries
            }
        }
    }
    ifile.close();
    cout << "Total profit is Rs. " << total_profit << endl;
}
void owner() {
    string password = "vending123";
    cout <<" Enter password : ";
    string ipass;
    cin>>ipass;
    if (ipass != password) {
        cout << "Wrong Password!\n";
        return;
    }
    
    int action;
    while (true) {
        cout << "\n--- Owner Menu ---\n";
        cout<< "(1) Add Items\n(2) See Profit\n(3) Done\n";
        cout << "Enter choice: ";
        if (!(cin >> action)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        try {
            if (action == 1) {
                Additems();
            }
            else if (action == 2) {
                seeprofit();
            }
            else if (action == 3) {
                break; 
            }
            else {
                cout << "Invalid menu option.\n";
            }
        } catch (const exception& e) {
            cout << "\n[Exception] " << e.what() << "\n\n";
        }
    }
}