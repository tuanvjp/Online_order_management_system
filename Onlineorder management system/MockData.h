#pragma once
#include "CustomerManager.h"
#include "OrderManager.h"

class MockData {
public:
    // Khai bao ham khoi tao du lieu mau
    static void init(CustomerManager& cm, OrderManager& om);
};


