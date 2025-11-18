#pragma once

#include <string_view>
#include <vector>
#include "simdjson.h"

using namespace simdjson;


class resource
{

public:
    resource(ondemand::object& jsonItem);

    bool beingModified = false;
    char editBuffer[64];  // dedicated buffer for rename

    std::vector<std::pair<std::string, std::string>> properties;
    std::unordered_map<std::string, std::string> sub_properties;

    std::string rawJsonString;
};