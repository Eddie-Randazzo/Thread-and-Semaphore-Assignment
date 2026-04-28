#include <iostream>
#include <thread>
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

Sem sem1(0);
Sem sem2(0);

void runMeFirst() {
    cout << "Run me first" << endl;
    sem1.post();
}

void runMeSecond() {
    sem1.wait();
    cout << "I run second" << endl;
    sem2.post();
}

void runMeThird() {
    sem2.wait();
    cout << "I run third" << endl;
}

int main() {
    thread t1(runMeFirst);
    thread t2(runMeSecond);
    thread t3(runMeThird);
    
    t1.join();
    t2.join();
    t3.join();

    return 0;
}