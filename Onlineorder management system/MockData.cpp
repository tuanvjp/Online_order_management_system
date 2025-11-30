#include "MockData.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> // Thu vien cho ham rand()
#include <ctime>   // Thu vien cho ham time()

using namespace std;

void MockData::init(CustomerManager& cm, OrderManager& om) {
    srand(time(0)); // Khoi tao hat giong ngau nhien theo thoi gian thuc

    // Mang du lieu mau de ghep
    string hos[] = { "Nguyen", "Tran", "Le", "Pham", "Hoang", "Huynh", "Phan", "Vu", "Vo", "Dang" };
    string tens[] = { "Tuan", "Dung", "Nam", "Hung", "Linh", "Lan", "Mai", "Hoa", "Minh", "Cuong" };
    string cities[] = { "Ha Noi", "TP HCM", "Da Nang", "Can Tho", "Hai Phong", "Hue", "Nha Trang", "Vung Tau" };

    cout << ">> [MockData] Dang tu dong sinh 100 du lieu mau... ";

    // 1. TAO 50 KHACH HANG (Ma tu KH0 -> KH49)
    for (int i = 0; i < 50; i++) {
        string id = "KH" + to_string(i);

        // Random Ho + Ten
        string name = hos[rand() % 10] + " " + tens[rand() % 10];

        // Random S?T: 090xxxxxxx
        string phone = "090" + to_string(1000000 + rand() % 9000000);

        // Random Thanh pho
        string addr = cities[rand() % 8];

        cm.addCustomer(id, name, phone, addr);
    }

    // 2. TAO 100 DON HANG (Ma tu 1000 -> 1099)
    for (int i = 0; i < 100; i++) {
        int orderID = 1000 + i;

        // Random khach hang mua don nay (tu KH0 den KH49)
        string cusID = "KH" + to_string(rand() % 50);

        // Random ngay
        string date = to_string(1 + rand() % 28) + "/" + to_string(1 + rand() % 12) + "/2025";

        // Random tien (100k -> 5 trieu)
        double money = 100000 + (rand() % 50) * 100000;

        om.addOrder(orderID, cusID, date, money);
    }

    cout << "XONG!\n";
}
