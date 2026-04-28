#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

class Sem {
private:
    int count;
    condition_variable cv;
    mutex mtx;
public:
    Sem(int v) { count = v; }

    void wait() {
        unique_lock<mutex> ulck(mtx);
        while (count <= 0) 
            cv.wait(ulck);
        count--;
    }
    void post() {
        unique_lock<mutex> ulck(mtx);
        count++;
        if (count > 0) cv.notify_one();
    }
};

Sem s(0);

void runMeFirst() {
    cout << "Run me first" << endl;
    s.post();
}

void runMeSecond() {
    s.wait();
    cout << "I run second" << endl;
}

int main() {
    thread t1(runMeFirst);
    thread t2(runMeSecond);
    
    t1.join();
    t2.join();

    return 0;
}