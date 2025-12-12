#pragma once
#include <vector>
#include <thread>
#include <functional>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>


class ThreadPool {
public:
    explicit ThreadPool(size_t n) : stopFlag(false) {
        for (size_t i = 0;i < n;++i)
            workers.emplace_back([this] { this->workerLoop(); });
    }
    ~ThreadPool() {
        {
            std::unique_lock lock(mx);
            stopFlag = true;
        }
        cv.notify_all();
        for (auto& t : workers) if (t.joinable()) t.join();
    }
    void post(std::function<void()> task) {
        {
            std::unique_lock lock(mx);
            tasks.push(std::move(task));
        }
        cv.notify_one();
    }
private:
    void workerLoop() {
        while (true) {
            std::function<void()> task;
            {
                std::unique_lock lock(mx);
                cv.wait(lock, [this] { return stopFlag || !tasks.empty(); });
                if (stopFlag && tasks.empty()) return;
                task = std::move(tasks.front());
                tasks.pop();
            }
            try { task(); }
            catch (...) {}
        }
    }
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex mx;
    std::condition_variable cv;
    bool stopFlag;
};