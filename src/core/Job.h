#pragma once
#include <string>
#include <map>


struct Job {
std::string id; // UUID or unique id
std::string type; // job type
std::string payload; // JSON or raw payload
};