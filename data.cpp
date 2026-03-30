#include "data.h"
#include <iostream>
#include <thread>
#include <mutex>


Data::Data(int val) : value(val) {}

int Data::getValue() const {
    return value;
}

void Data::setValue(int val) {
    value = val;
}

std::mutex& Data::getMutex() {
    return mtx;
}

void swap_lock(Data& a, Data& b) {
   
    if (&a == &b) return;

    std::unique_lock<std::mutex> lock1(a.getMutex(), std::defer_lock);
    std::unique_lock<std::mutex> lock2(b.getMutex(), std::defer_lock);

    std::lock(lock1, lock2);

  
    int temp = a.getValue();
    a.setValue(b.getValue());
    b.setValue(temp);


}


void swap_scoped_lock(Data& a, Data& b) {
    
    if (&a == &b) return;
    std::scoped_lock lock(a.getMutex(), b.getMutex());

  
    int temp = a.getValue();
    a.setValue(b.getValue());
    b.setValue(temp);
}


void swap_unique_lock(Data& a, Data& b) {
   
    if (&a == &b) return;

    std::unique_lock<std::mutex> lock1(a.getMutex(), std::defer_lock);
    std::unique_lock<std::mutex> lock2(b.getMutex(), std::defer_lock);

    std::lock(lock1, lock2);

  
    int temp = a.getValue();
    a.setValue(b.getValue());
    b.setValue(temp);

}


void demonstrateSwap() {
    Data data1(100);
    Data data2(200);

    std::cout << "до метода swap:" << std::endl;
    std::cout << "data1: " << data1.getValue() << ", data2: " << data2.getValue() << std::endl;

    std::cout << "\n»спользу€ swap_lock:" << std::endl;
    swap_lock(data1, data2);
    std::cout << "data1: " << data1.getValue() << ", data2: " << data2.getValue() << std::endl;

    std::cout << "\n»спользу€ swap_scoped_lock:" << std::endl;
    swap_scoped_lock(data1, data2);
    std::cout << "data1: " << data1.getValue() << ", data2: " << data2.getValue() << std::endl;

    std::cout << "\n»спользу€ swap_unique_lock:" << std::endl;
    swap_unique_lock(data1, data2);
    std::cout << "data1: " << data1.getValue() << ", data2: " << data2.getValue() << std::endl;
}


void threadExample() {
    Data sharedData1(42);
    Data sharedData2(84);

    auto swapTask = [](Data& a, Data& b, int id) {
        std::cout << "Thread " << id << " »спользуем swap..." << std::endl;
        swap_scoped_lock(a, b);  
        std::cout << "Thread " << id << std::endl;
        };

    std::thread t1(swapTask, std::ref(sharedData1), std::ref(sharedData2), 1);
    std::thread t2(swapTask, std::ref(sharedData1), std::ref(sharedData2), 2);

    t1.join();
    t2.join();

    std::cout << "‘инальные значени€: data1 = " << sharedData1.getValue()
        << ", data2 = " << sharedData2.getValue() << std::endl;
}