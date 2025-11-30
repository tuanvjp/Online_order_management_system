#include "OrderManager.h"

OrderManager::OrderManager() {
    root = nullptr;
}

// --- PRIVATE ---

BSTNode* OrderManager::insertRec(BSTNode* node, Order ord) {
    if (node == nullptr) {
        BSTNode* newNode = new BSTNode;
        newNode->data = ord;
        newNode->left = newNode->right = nullptr;
        return newNode;
    }
    if (ord.orderID < node->data.orderID)
        node->left = insertRec(node->left, ord);
    else if (ord.orderID > node->data.orderID)
        node->right = insertRec(node->right, ord);
    else
        cout << ">> Loi: Ma don hang " << ord.orderID << " da ton tai!\n";
    return node;
}

BSTNode* OrderManager::searchRec(BSTNode* node, int id) {
    if (node == nullptr || node->data.orderID == id) return node;
    if (id < node->data.orderID) return searchRec(node->left, id);
    return searchRec(node->right, id);
}

BSTNode* OrderManager::minValueNode(BSTNode* node) {
    BSTNode* current = node;
    while (current && current->left != nullptr) current = current->left;
    return current;
}

BSTNode* OrderManager::deleteRec(BSTNode* node, int id) {
    if (node == nullptr) return node;
    if (id < node->data.orderID)
        node->left = deleteRec(node->left, id);
    else if (id > node->data.orderID)
        node->right = deleteRec(node->right, id);
    else {
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        BSTNode* temp = minValueNode(node->right);
        node->data = temp->data;
        node->right = deleteRec(node->right, temp->data.orderID);
    }
    return node;
}

void OrderManager::inorderRec(BSTNode* node, CustomerManager& cm) {
    if (node != nullptr) {
        inorderRec(node->left, cm);

        // Logic lien ket: Dung ID khach hang trong don -> tim trong Hash Table -> lay Tên
        string cusName = "Unknown";
        Customer* cus = cm.findCustomer(node->data.customerID);
        if (cus != nullptr) cusName = cus->name;

        cout << left << setw(10) << node->data.orderID
            << setw(10) << node->data.customerID
            << setw(25) << cusName
            << setw(15) << node->data.date
            << setw(15) << (long)node->data.totalMoney << endl;

        inorderRec(node->right, cm);
    }
}

// --- PUBLIC ---

void OrderManager::addOrder(int id, string cusID, string date, double money) {
    root = insertRec(root, { id, cusID, date, money });
}

void OrderManager::removeOrder(int id) {
    if (searchOrder(id) == nullptr) {
        cout << ">> Loi: Khong tim thay don hang de xoa!\n";
        return;
    }
    root = deleteRec(root, id);
    cout << ">> Da xoa don hang " << id << endl;
}

Order* OrderManager::searchOrder(int id) {
    BSTNode* res = searchRec(root, id);
    if (res != nullptr) return &(res->data);
    return nullptr;
}

void OrderManager::displayAllOrders(CustomerManager& cm) {
    cout << "\n------------------ DANH SACH DON HANG ------------------\n";
    cout << left << setw(10) << "ID Don" << setw(10) << "Ma KH" << setw(25) << "Ten KH" << setw(15) << "Ngay" << setw(15) << "Tong Tien" << endl;
    cout << "--------------------------------------------------------\n";
    if (root == nullptr) cout << "(Danh sach trong)\n";
    else inorderRec(root, cm);
}
