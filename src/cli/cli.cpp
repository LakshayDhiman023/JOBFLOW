#include <iostream>
#include <memory>
#include "../core/Job.h"
#include "../persistence/InMemoryJobRepository.h"
#include "../scheduler/SimpleScheduler.h"


#include <chrono>


std::string make_id() {
    using namespace std::chrono;
    return std::to_string(duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count());
}


int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: taskforge-cli [submit|get|list] ...\n";
        return 1;
    }
    auto repo = std::make_shared<InMemoryJobRepository>();
    SimpleScheduler sched(repo, 2);
    sched.start();


    std::string cmd = argv[1];
    if (cmd == "submit") {
        if (argc < 4) { std::cerr << "submit <type> <payload>\n"; return 1; }
        Job j{ make_id(), argv[2], argv[3] };
        sched.submit(j);
        std::cout << "Submitted job " << j.id << "\n";
        // keep the process alive to allow threadpool to run tasks briefly
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    else if (cmd == "list") {
        auto jobs = repo->listJobs();
        for (auto& j : jobs) {
            std::cout << j.id << " " << j.type << " " << j.payload << "\n";
        }
    }
    else {
        std::cerr << "unknown command\n";
    }
    sched.stop();
    return 0;
}