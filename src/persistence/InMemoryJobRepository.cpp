#include "InMemoryJobRepository.h"
#include <chrono>


void InMemoryJobRepository::saveJob(const Job& job) {
    std::lock_guard lock(mx_);
    jobs_.emplace(job.id, job);
}


void InMemoryJobRepository::updateJobStatus(const std::string& jobId, const std::string& status) {
    // For M0 we only store job objects; status can be stored in payload/meta later.
    (void)jobId; (void)status;
}


std::optional<Job> InMemoryJobRepository::getJob(const std::string& jobId) {
    std::lock_guard lock(mx_);
    auto it = jobs_.find(jobId);
    if (it == jobs_.end()) return std::nullopt;
    return it->second;
}


std::vector<Job> InMemoryJobRepository::listJobs() {
    std::lock_guard lock(mx_);
    std::vector<Job> out;
    out.reserve(jobs_.size());
    for (auto& p : jobs_) out.push_back(p.second);
    return out;
}