#pragma once
#include "../core/IJobRepository.h"
#include "../core/ThreadPool.h"
#include <memory>


class SimpleScheduler {
public:
    SimpleScheduler(std::shared_ptr<IJobRepository> repo, size_t workers = 4);
    void start();
    void stop();
    void submit(const Job& job);
private:
    void workerLoop();
    std::shared_ptr<IJobRepository> repo_;
    ThreadPool pool_;
    std::atomic<bool> running_;
};