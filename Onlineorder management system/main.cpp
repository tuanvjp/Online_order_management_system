#include <iostream>
#include <string>
#include "CustomerManager.h"
#include "OrderManager.h"
#include "MockData.h" 

using namespace std;

// Ham ho tro nhap chuoi co khoang trang
void inputString(string& str) {
    cin.ignore();
    getline(cin, str);
}

int main() {
    CustomerManager cm;
    OrderManager om;

    // Tu dong sinh du lieu mau
    MockData::init(cm, om);
    cout << "\n-------------------------------------------------\n";

    int choice;
    do {
        cout << "\n=== HE THONG QUAN LY DON HANG & KHACH HANG ===\n";
        cout << "1. Quan ly KHACH HANG\n";
        cout << "2. Quan ly DON HANG\n";
        cout << "0. Thoat\n";
        cout << "Nhap lua chon: ";
        cin >> choice;

        if (choice == 1) {
            int subChoice;
            cout << "\n   --- MENU KHACH HANG ---\n";
            cout << "   1. Xem danh sach\n";
            cout << "   2. Them khach hang\n";
            cout << "   3. Tim kiem khach hang\n";
            cout << "   Nhap lua chon: ";
            cin >> subChoice;

            if (subChoice == 1) cm.displayAll();
            else if (subChoice == 2) {
                string id, name, phone, addr;
                cout << "   Nhap Ma KH: "; cin >> id;
                if (cm.findCustomer(id)) cout << "   => Loi: Ma KH nay da ton tai!\n";
                else {
                    cout << "   Nhap Ho Ten: "; inputString(name);
                    cout << "   Nhap SDT: "; cin >> phone;
                    cout << "   Nhap Dia Chi: "; inputString(addr);
                    cm.addCustomer(id, name, phone, addr);
                }
            }
            else if (subChoice == 3) {
                string id;
                cout << "   Nhap Ma KH can tim: "; cin >> id;
                Customer* c = cm.findCustomer(id);
                if (c) cout << "   => TIM THAY: " << c->name << " - SDT: " << c->phone << " - DC: " << c->address << endl;
                else cout << "   => Khong tim thay!\n";
            }
        }
        else if (choice == 2) {
            int subChoice;
            cout << "\n   --- MENU DON HANG ---\n";
            cout << "   1. Xem danh sach don hang\n";
            cout << "   2. Them don hang moi\n";
            cout << "   3. Xoa don hang\n";
            cout << "   4. Tim kiem don hang\n";
            cout << "   Nhap lua chon: ";
            cin >> subChoice;

            if (subChoice == 1) om.displayAllOrders(cm);
            else if (subChoice == 2) {
                string cusID;
                cout << "   Nhap Ma KH mua hang: "; cin >> cusID;
                if (cm.findCustomer(cusID) == nullptr) cout << "   => Loi: Khach hang khong ton tai! Can tao KH truoc.\n";
                else {
                    int id; string date; double money;
                    cout << "   Nhap Ma Don Hang (so): "; cin >> id;
                    if (om.searchOrder(id)) cout << "   => Loi: Ma don hang da ton tai!\n";
                    else {
                        cout << "   Nhap Ngay: "; cin >> date;
                        cout << "   Nhap Tong Tien: "; cin >> money;
                        om.addOrder(id, cusID, date, money);
                        cout << "   => Them don hang thanh cong!\n";
                    }
                }
            }
            else if (subChoice == 3) {
                int id; cout << "   Nhap ID don hang can xoa: "; cin >> id;
                om.removeOrder(id);
            }
            else if (subChoice == 4) {
                int id; cout << "   Nhap ID don hang can tim: "; cin >> id;
                Order* o = om.searchOrder(id);
                if (o) {
                    Customer* c = cm.findCustomer(o->customerID);
                    cout << "   => Don hang: " << o->orderID
                        << " | Ngay: " << o->date
                        << " | Khach: " << (c ? c->name : "Unknown")
                        << " | Tien: " << (long)o->totalMoney << endl;
                }
                else cout << "   => Khong tim thay don hang!\n";
            }
        }
    } while (choice != 0);

    return 0;
}