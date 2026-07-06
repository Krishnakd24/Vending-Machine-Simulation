#include "model.h"
#include<unordered_map>
#include<fstream>
#include<iostream>
#include<vector>
#include<string.h>
#include<sstream>
#include<limits>
#include<stdexcept>

using namespace std;

vector<Product> products;

void getproducts() {
    products.clear();
    ifstream infile("input.txt");
    if(!infile){
        throw runtime_error("Error: input.txt could not be opened.");
    }
    string line;
    while(getline(infile,line)){
        if (line.empty()) continue;
        stringstream ss(line);
        string part;
        vector<string> row;
        while(getline(ss, part, ',')){
            row.push_back(part);
        }
        if (row.size() < 4) continue;
        try {
            int id = stoi(row[0]);
            string name = row[1];
            int price = stoi(row[2]);
            int stock = stoi(row[3]);
            Product newproduct(id,name,price,stock);
            products.push_back(newproduct);    
        } catch (...) {
            // skip invalid rows
            continue;
        }
    }
    infile.close();
}
string showallproductsowner() {
    string s;
    for (auto i : products) {
        s += i.displayname();
    }
    return s;
}
string showallproducts() {
    string s;
    for (auto i: products) {
        if (i.getstock() > 0) {
            s += i.displayname();
        }
    }
    return s;
}
Product* chooseproduct() {
    cout<< " Available Products : \n"<<showallproducts();
    cout<<" Select the number of the Product : ";
    int choice;
    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid product number: ";
    }
    if(choice < 1 || choice > products.size()){
        cout<<" Product not found!\n";
        return NULL;
    }
    return &products[choice-1];
}

bool Checkout(Cart &cart){
    if(cart.isEmpty()){
        return false;
    }
    unordered_map<int,int> bought = cart.getcart();
    int total=cart.getTotal();
    cout<<" Please pay a total of Rs. "<<total<<endl;
    int cash;
    while (!(cin >> cash)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid cash amount: ";
    }
    if(cash>=total){
        ifstream file("input.txt");
        if (!file) {
            throw runtime_error("Error: Could not open input.txt for writing checkout.");
        }
        ofstream ofile("temp.txt");
        if (!ofile) {
            file.close();
            throw runtime_error("Error: Could not open temp.txt for writing checkout.");
        }
        string line;
        while(getline(file,line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string item_id, item_name, item_price, item_stock;
            if (getline(ss, item_id, ',') &&
                getline(ss, item_name, ',') &&
                getline(ss, item_price, ',') &&
                getline(ss, item_stock, ',')) {
                int id = stoi(item_id);
                int stock_val = stoi(item_stock);
                int qty_bought = bought.count(id) ? bought[id] : 0;
                int remaining_stock = stock_val - qty_bought;
                if (remaining_stock < 0) {
                    file.close();
                    ofile.close();
                    throw runtime_error("Error: Insufficient stock for product '" + item_name + "'.");
                }
                ofile << id << "," << item_name << "," << item_price << "," << remaining_stock << "\n";
            }
        }
        file.close();
        ofile.close();
        remove("input.txt");
        rename("temp.txt" , "input.txt");
        ofstream outfile("profit.txt",ios::app);
        if (!outfile) {
            throw runtime_error("Error: Could not open profit.txt to log the transaction.");
        }
        string x = cart.viewcart() + "\n";
        
        outfile << x;
        outfile.close();
        cout<<" Change -- Rs. "<<cash-total<<"\n";
        cout<<" Thankyou for shopping :) \n";
        return true;
    }
    else{
        cout<<" Insufficient Cash\n";
        return false;
    }
}
void buyer(){
    int action;
    Cart cart;
    while(true){
        cout << "\n--- Buyer Menu ---\n";
        cout<<"(1) Add Item\n"<<"(2) View Cart\n"<<"(3) Checkout\n"<<"(4) Back\n";
        cout << "Enter choice: ";
        if (!(cin >> action)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid choice number.\n";
            continue;
        }

        try {
            if(action==1){
                getproducts(); // load latest stock state
                Product* p = chooseproduct();
                if (p != NULL) {
                    cart.addproduct(*p);
                    cout << "Product successfully added to cart.\n";
                }
            }
            
            else if(action==2){
                string s=cart.viewcart();
                cout<<s;
            }

            else if(action==3){
                if(Checkout(cart)){
                    break;
                }
            }
            else if(action==4){
                break;
            }
            else {
                cout << "Invalid menu option. Please select 1-4.\n";
            }
        } catch (const exception& e) {
            cout << "\n[Exception] " << e.what() << "\n\n";
        }
    }
}
