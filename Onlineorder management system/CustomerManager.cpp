#include "CustomerManager.h"

// Constructor
CustomerManager::CustomerManager() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        buckets[i] = nullptr;
    }
}

// Destructor
CustomerManager::~CustomerManager() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = buckets[i];
        while (current != nullptr) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

// Ham bam
int CustomerManager::hashFunction(string key) {
    int sum = 0;
    for (char c : key) sum += tolower(c);
    return sum % TABLE_SIZE;
}

// Them khach hang
void CustomerManager::addCustomer(string id, string name, string phone, string address) {
    if (findCustomer(id) != nullptr) {
        cout << ">> Loi: Ma KH " << id << " da ton tai!\n";
        return;
    }

    int index = hashFunction(id);
    HashNode* newNode = new HashNode;
    newNode->data = { id, name, phone, address };

    // Chen vao dau danh sach (Chaining)
    newNode->next = buckets[index];
    buckets[index] = newNode;

    cout << ">> Da them khach hang thanh cong!\n";
}

// Tim kiem khach hang
Customer* CustomerManager::findCustomer(string id) {
    int index = hashFunction(id);
    HashNode* current = buckets[index];
    while (current != nullptr) {
        if (current->data.id == id) {
            return &(current->data);
        }
        current = current->next;
    }
    return nullptr;
}

// Hien thi danh sach
void CustomerManager::displayAll() {
    cout << "\n---------------- DANH SACH KHACH HANG ----------------\n";
    cout << left << setw(10) << "Ma KH" << setw(25) << "Ho Ten" << setw(15) << "SDT" << setw(20) << "Dia Chi" << endl;
    cout << "------------------------------------------------------\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* temp = buckets[i];
        while (temp != nullptr) {
            cout << left << setw(10) << temp->data.id
                << setw(25) << temp->data.name
                << setw(15) << temp->data.phone
                << setw(20) << temp->data.address << endl;
            temp = temp->next;
        }
    }
}