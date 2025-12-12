#include <iostream>
#include "../src/persistence/InMemoryJobRepository.h"


int main() {
    InMemoryJobRepository repo;
    Job j{ "1","t","p" };
    repo.saveJob(j);
    auto maybe = repo.getJob("1");
    if (!maybe) return 1;
    std::cout << "OK\n";
    return 0;
}