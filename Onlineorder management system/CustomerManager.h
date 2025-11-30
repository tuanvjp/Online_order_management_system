#pragma once
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Cau truc du lieu Khach hang
struct Customer {
    string id;
    string name;
    string phone;
    string address;
};

// Node cho Hash Table
struct HashNode {
    Customer data;
    HashNode* next;
};

class CustomerManager {
private:
    static const int TABLE_SIZE = 101;
    HashNode* buckets[TABLE_SIZE]; // Mang cac con tro

    // Ham bam (Private)
    int hashFunction(string key);

public:
    CustomerManager();  // Constructor
    ~CustomerManager(); // Destructor

    void addCustomer(string id, string name, string phone, string address);
    Customer* findCustomer(string id);
    void displayAll();
};

