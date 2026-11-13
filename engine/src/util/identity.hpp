#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct Identity
{
    uint32_t ID;
    std::string name;
    std::string type;
    std::vector<std::string> tags;
};