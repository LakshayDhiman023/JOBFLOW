#pragma once
#include "Job.h"
#include <optional>
#include <vector>


struct IJobRepository {
    virtual ~IJobRepository() = default;
    virtual void saveJob(const Job& job) = 0;
    virtual void updateJobStatus(const std::string& jobId, const std::string& status) = 0;
    virtual std::optional<Job> getJob(const std::string& jobId) = 0;
    virtual std::vector<Job> listJobs() = 0;
};