#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "CustomerManager.h" 

using namespace std;

struct Order {
    int orderID;
    string customerID;
    string date;
    double totalMoney;
};

struct BSTNode {
    Order data;
    BSTNode* left;
    BSTNode* right;
};

class OrderManager {
private:
    BSTNode* root;

    // Cac ham de quy (Private helpers)
    BSTNode* insertRec(BSTNode* node, Order ord);
    BSTNode* searchRec(BSTNode* node, int id);
    BSTNode* minValueNode(BSTNode* node);
    BSTNode* deleteRec(BSTNode* node, int id);
    void inorderRec(BSTNode* node, CustomerManager& cm); // Truyen tham chieu CM de tra cuu ten

public:
    OrderManager();
    void addOrder(int id, string cusID, string date, double money);
    void removeOrder(int id);
    Order* searchOrder(int id);
    void displayAllOrders(CustomerManager& cm); // Can object CM de hien thi ten KH
};


