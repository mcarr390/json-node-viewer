#pragma once

#include <string_view>
#include <vector>
#include "simdjson.h"

using namespace simdjson;


class resource
{

public:
    //resource(std::string key, std::string value);
    resource(std::string res_name);
    resource(std::string name, ondemand::object& jsonItem);
    resource(std::string name, std::vector<std::string> values);
    resource(std::string name, std::string value);
    //resource(ondemand::field& field);
    std::string resource_key;

    std::vector<std::string> scalar_values;
    std::vector<resource> resources;

    bool beingModified = false;

private:
    resource ParseAsObject(std::string res_name, simdjson::ondemand::value value);
    void ParseAsArray(ondemand::array& resourcesArray);


    //std::vector<std::pair<std::string, std::string>> properties;

    //std::unordered_map<std::string, std::string> sub_properties;

};

class sub_resource
{

};