#pragma once



#include <mutex>

class Data {
private:
    int value;
    std::mutex mtx;

public:
    Data(int val = 0);

    int getValue() const;
    void setValue(int val);
    std::mutex& getMutex();
};


void swap_lock(Data& a, Data& b);
void swap_scoped_lock(Data& a, Data& b);
void swap_unique_lock(Data& a, Data& b);
void demonstrateSwap();
void threadExample();


