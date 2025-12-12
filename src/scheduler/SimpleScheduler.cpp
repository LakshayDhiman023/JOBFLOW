#include "SimpleScheduler.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <uuid/uuid.h>


SimpleScheduler::SimpleScheduler(std::shared_ptr<IJobRepository> repo, size_t workers)
    : repo_(repo), pool_(workers), running_(false) {
}


void SimpleScheduler::start() {
    running_ = true;
    // In M0 we do not need a background thread — tasks are executed when submitted
}


void SimpleScheduler::stop() {
    running_ = false;
}


void SimpleScheduler::submit(const Job& job) {
    repo_->saveJob(job);
    // simulate executing job in threadpool
    pool_.post([job]() {
        std::cout << "Executing job: " << job.id << " type=" << job.type << " payload=" << job.payload << "\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "Finished job: " << job.id << "\n";
        });
}