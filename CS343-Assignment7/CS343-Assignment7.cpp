#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;
mutex fork_l;
mutex fork_r;

void philosopher(int id) {
    for (int i = 0; i < 5; ++i) {
        cout << "Philosopher " << id << " is thinking..." << endl;
        this_thread::sleep_for(chrono::seconds(1));

        if (id == 0) {
            fork_l.lock();
            cout << "Philosopher " << id << " picked up left fork." << endl;
            fork_r.lock();
            cout << "Philosopher " << id << " picked up right fork." << endl;
        }
        else {
            fork_r.lock();
            cout << "Philosopher " << id << " picked up right fork." << endl;
            fork_l.lock();
            cout << "Philosopher " << id << " picked up left fork." << endl;
        }
        cout << "Philosopher " << id << " is eating..." << endl;
        this_thread::sleep_for(chrono::seconds(2));
        fork_l.unlock();
        fork_r.unlock();
        cout << "Philosopher " << id << " put down both forks." << endl;
    }
}

int main() {
    thread philosophers[2];
    philosophers[0] = thread(philosopher, 0);
    philosophers[1] = thread(philosopher, 1);
    philosophers[0].join();
    philosophers[1].join();
    cout << "All philosophers are done eating." << endl;
    return 0;
}