#include "resource.hpp"
#include "../include/resource.hpp"
#include <iostream>
#include <string>
#include "simdjson.h"

resource::resource()
{}

/// @brief create resource from a single value
/// @param resource_name 
resource::resource(std::string resource_name, DataType data_type)
{
    resource_key = resource_name;
    type = data_type;
}

resource::resource(std::string name, std::string value, resource::DataType data_type)
{
    resource_key = name;
    type = data_type;
    scalar_values.emplace_back(value);
}

/// @brief create resource from an object
/// @param name 
/// @param obj 
resource::resource(std::string name, simdjson::arm64::ondemand::object& obj, resource::DataType data_type) {
    using namespace simdjson;

    type = data_type;

    for (ondemand::field field : obj) {

        auto key_result = field.unescaped_key();
        if (key_result.error()) continue;
        std::string key{ key_result.value() };

        ondemand::value value = field.value();


        resources.emplace_back(CreateResource(key, value));
        
        resource_key = key;

    }
}

std::string get_string(ondemand::value value)
{
    auto type_res = value.type();

    auto type = type_res.value();

    switch (type)
    {
        case ondemand::json_type::string: {
                std::string s{ value.get_string().value() };
                return s;
        }

        case ondemand::json_type::number: {
                double num = value.get_double().value();
                std::string s = std::to_string(num);
                return s;
        }


        case ondemand::json_type::boolean: {
                bool b = value.get_bool().value();
                std::string s = std::to_string(b);
                return s;

        }

        case ondemand::json_type::null: {
                return "null";
        }
    }
}

resource resource::CreateResource(std::string resource_name, ondemand::value value)
{
    using namespace simdjson;

    auto type_res = value.type();

    auto type = type_res.value();

    try {


        if (ondemand::json_type::object)
        {

            resource new_resource(resource_name, resource::DataType::Object);

            ondemand::object json_object = value.get_object().value();

            for(ondemand::field field : json_object){


                std::string field_key{field.unescaped_key().value()};

                auto field_value = field.value();

                new_resource.resources.emplace_back(CreateResource(field_key, field_value));
            }

            return new_resource;

        }

        if ( ondemand::json_type::array)
        {
            ondemand::array arr = value.get_array().value();
            resource new_resource(resource_name, resource::DataType::Array);
            new_resource.type = resource::DataType::Array;

            for(ondemand::value array_element : arr){

                auto type_res = array_element.type();

                auto type = type_res.value();

                if (type == ondemand::json_type::object)
                {
                    new_resource.resources.emplace_back(CreateResource(resource_name, array_element));
                }
                else
                {

                }
            }
            return new_resource;
        }
        else
        {
            std::string s = get_string(value);
        }

        case ondemand::json_type::string: {
            std::string s{ value.get_string().value() };
            return resource(resource_name, std::move(s), resource::DataType::String);
            break;
        }

        case ondemand::json_type::number: {
            double num = value.get_double().value();
            std::string s = std::to_string(num);
            return resource(resource_name, std::move(s), resource::DataType::Number);
        }


        case ondemand::json_type::boolean: {
            bool b = value.get_bool().value();
            std::string s = std::to_string(b);
            return resource(resource_name, std::move(s), resource::DataType::Bool);

        }

        case ondemand::json_type::null: {
            return resource(resource_name, "null", resource::DataType::String);
        }

    }

    catch (const simdjson::simdjson_error& e) {
        std::cerr << "simdjson exception in ParseAsObject: " << e.what() << "\n";
    }
}

