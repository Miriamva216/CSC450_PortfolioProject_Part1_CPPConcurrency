#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
bool done = false;

void countUp() {
    for (int i = 0; i <= 20; i++) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            std::cout << "Thread 1 (up): " << i << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    {
        std::lock_guard<std::mutex> lock(mtx);
        done = true;
    }
    cv.notify_one();
}

void countDown() {
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { return done; });
    }

    for (int i = 20; i >= 0; i--) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            std::cout << "Thread 2 (down): " << i << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    std::cout << "Starting C++ concurrency demo..." << std::endl;

    std::thread t1(countUp);
    std::thread t2(countDown);

    t1.join();
    t2.join();

    std::cout << "Both threads have finished." << std::endl;
    return 0;
}
