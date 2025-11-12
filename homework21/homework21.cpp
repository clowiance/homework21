#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;

mutex mtx;
vector<int> data_vector;
int read_index = 0;
bool production_done = false;
const int total_items = 20;

void producer() {
    for (int i = 1; i <= total_items; i++) {
        {
            lock_guard<mutex> lock(mtx);
            data_vector.push_back(i);
            cout << "виробник додав: " << i << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    {
        lock_guard<mutex> lock(mtx);
        production_done = true;
    }
}

void consumer() {
    while (true) {
        int value = -1;
        {
            lock_guard<mutex> lock(mtx);
            if (read_index < data_vector.size()) {
                value = data_vector[read_index];
                read_index++;
            }
            else if (production_done) {
                break;
            }
        }

        if (value != -1) {
            cout << "споживач забрав: " << value << endl;
            this_thread::sleep_for(chrono::milliseconds(150));
        }
        else {
            this_thread::sleep_for(chrono::milliseconds(50));
        }
    }
}

int main() {
    setlocale(LC_ALL, "ukr");

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    cout << "бюджет закiнчився, програма успiшно крашнулась" << endl;
}
