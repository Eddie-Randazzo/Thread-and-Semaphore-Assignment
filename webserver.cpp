#include <iostream>
#include <string>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <random>
#include <vector>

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

struct requestStructure {
    int request_id;
    string ip_address;
    string page_requested;
};

queue<requestStructure> msg_queue;
mutex queue_mutex;
mutex cout_mutex;
int shared_counter = 0;

Sem empty_slots(100);
Sem full_slots(0);

string webPages[10] = {
    "google.com",
    "yahoo.com",
    "bing.com",
    "github.com",
    "stackoverflow.com",
    "reddit.com",
    "wikipedia.org",
    "amazon.com",
    "netflix.com",
    "apple.com"
};

void listen() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> sleep_dist(1, 3);
    uniform_int_distribution<> page_dist(0, 9);

    for (int i = 0; i < 5; ++i) {
        this_thread::sleep_for(chrono::seconds(sleep_dist(gen)));

        requestStructure req;
        empty_slots.wait();
        {
            lock_guard<mutex> lock(queue_mutex);
            req.request_id = ++shared_counter;
            req.ip_address = "";
            req.page_requested = webPages[page_dist(gen)];
            msg_queue.push(req);
        }

        full_slots.post();
    }
}

void do_request(int thread_id) {
    while (true) {
        full_slots.wait();

        requestStructure req;
        {
            lock_guard<mutex> lock(queue_mutex);
            if (msg_queue.empty()) {
                full_slots.post();
                break;
            }
            req = msg_queue.front();
            msg_queue.pop();
        }

        empty_slots.post();

        {
            lock_guard<mutex> screen_lock(cout_mutex);
            cout << "thread " << thread_id << " completed request " << req.request_id << " requesting webpage " << req.page_requested << endl;
        }
    }
}

int main() {
    int n = 3;
    thread listener_thread(listen);
    vector<thread> workers;

    for (int i = 0; i < n; ++i) {
        workers.push_back(thread(do_request, i + 1));
    }
    listener_thread.join();

    this_thread::sleep_for(chrono::seconds(5));

    cout << "Server simulation finished." << endl;
    return 0;
}