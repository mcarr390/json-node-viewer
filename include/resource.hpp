#pragma once

#include <string_view>
#include <vector>
#include "simdjson.h"

using namespace simdjson;


class resource
{

public:

enum class DataType {
    String,
    Bool,
    Number,
    Array,
    Object
};
    resource();
    resource(std::string res_name, DataType data_type);
    resource(std::string name, ondemand::object& jsonItem, DataType data_type);
    resource(std::string name, std::string value, DataType data_type);
    std::string resource_key;

    std::vector<std::string> scalar_values;
    std::vector<resource> resources;

    bool beingModified = false;

    
    DataType type;

private:
    resource CreateResource(std::string res_name, simdjson::ondemand::value value);
    void ParseAsArray(ondemand::array& resourcesArray);


    //std::vector<std::pair<std::string, std::string>> properties;

    //std::unordered_map<std::string, std::string> sub_properties;

};

