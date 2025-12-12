#pragma once
#include "../core/IJobRepository.h"
#include <unordered_map>
#include <mutex>


class InMemoryJobRepository : public IJobRepository {
    public:
        InMemoryJobRepository() = default;
        void saveJob(const Job& job) override;
        void updateJobStatus(const std::string& jobId, const std::string& status) override;
        std::optional<Job> getJob(const std::string& jobId) override;
        std::vector<Job> listJobs() override;
        private:
        std::unordered_map<std::string, Job> jobs_;
        std::mutex mx_;
};