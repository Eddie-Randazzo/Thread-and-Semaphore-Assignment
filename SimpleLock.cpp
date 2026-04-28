#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

int balance = 200;
mutex mtx;

void f1() {
    for (int i = 0; i < 100; i++) {
        mtx.lock();
        balance += 10;
        mtx.unlock();
    }
}

void f2() {
    for (int i = 0; i < 100; i++) {
        mtx.lock();
        balance -= 5;
        mtx.unlock();
    }
}

int main() {
    thread t1(f1);
    thread t2(f1);
    thread t3(f2);
    thread t4(f2);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    cout << "Final value of balance: " << balance << endl;
    return 0;
}