#include "resource.hpp"
#include "../include/resource.hpp"

#include <iostream>
#include <string>
#include "simdjson.h"

resource::resource(std::string res_name)
{
    resource_key = res_name;
}

resource::resource(std::string name, simdjson::arm64::ondemand::object& obj) {
    using namespace simdjson;

    //std::cout << obj <<"\n";

    for (ondemand::field f : obj) {
        auto key_res = f.unescaped_key();
        if (key_res.error()) continue;
        std::string key{ key_res.value() };

        ondemand::value val = f.value();

        //auto r = ParseAsObject(key, val);

        resources.emplace_back(ParseAsObject(key, val));
        // if (t == ondemand::json_type::object) {
        //     // nested object: recurse if you want, or flatten differently
        //     ondemand::object nested = val.get_object().value();
        //     //ParseAsObject(nested);
        //     // e.g. resource sr(nested);
        //     // maybe store nested differently; don't also call raw_json() now
        //     continue;
        // }

        auto raw_res = val.raw_json();
        if (raw_res.error()) continue;
        std::string value{ raw_res.value() };

        resource_key = key;

        //properties.emplace_back(std::move(key), std::move(value));
    }
}

resource resource::ParseAsObject(std::string res_name, ondemand::value value)
{
    using namespace simdjson;

    auto type_res = value.type();
    //if (type_res.error()) return nullptr;

    auto type = type_res.value();

    try {
        switch (type) {
            case ondemand::json_type::object: {

                resource res(res_name);
                // If you want, treat this as a resource / nested object
                ondemand::object nested = value.get_object().value();
                for(ondemand::field sf : nested){

                    auto sk = sf.unescaped_key().value();
                    std::string skey{sk};

                    auto v = sf.value();

                    res.resources.emplace_back(ParseAsObject(skey, v));
                }
                    return res;
                //return ParseAsObject(name, value);
                // Example: build a resource from it
                // resource r(nested);
                // resources.emplace_back(r);
                // resources.push_back(std::move(r));
                break;
            }

            case ondemand::json_type::array: {
                ondemand::array arr = value.get_array().value();
                resource res(res_name);
                // If you want, treat this as a resource / nested object
                //ondemand::object nested = value.get_object().value();

                for(ondemand::value sf : arr){

                    res.resources.emplace_back(ParseAsObject(res_name, sf));

                }
                return res;
                break;
            }

            case ondemand::json_type::string: {
                std::string s{ value.get_string().value() };
                return resource(res_name, std::move(s));
                break;
            }

            case ondemand::json_type::number: {
                double num = value.get_double().value();    // or get_int64(), etc.
                std::string s = std::to_string(num);        // your own string form
                return resource(res_name, std::move(s));
            }


            case ondemand::json_type::boolean: {
                bool b = value.get_bool().value();
                std::string s = std::to_string(b);
                return resource(res_name, std::move(s));

            }

            case ondemand::json_type::null: {
                return resource(res_name, "null");

                break;
            }
        }
    }

    catch (const simdjson::simdjson_error& e) {
        std::cerr << "simdjson exception in ParseAsObject: " << e.what() << "\n";
    }
}

resource::resource(std::string name, std::string value)
{
    resource_key = name;
    scalar_values.emplace_back(value);
}
resource::resource(std::string name, std::vector<std::string> values)
{
    resource_key = name;
    scalar_values = values;
}


// void resource::ParseAsArray(ondemand::array& resourcesArray)
// {
//     for (ondemand::object res : resourcesArray)
//     {
//
//         ondemand::object &jsonItem = res;
//
//         resource r(jsonItem);
//
//         resources.push_back(r);
//     }
// }

// resource::resource(ondemand::field& field){
//
//
//     auto k = field.unescaped_key().value();
//
//     std::string key{k};
//
//     auto t = field.value().type().value();
//
//     if(t == ondemand::json_type::object){
//
//         ondemand::object obj = field.value().get_object().value();
//
//         resource sr(obj);
//
//         // for(ondemand::field sf : obj){
//         //     auto sk = sf.unescaped_key().value();
//         //     std::string skey{sk};
//
//         //     auto sraw = sf.value().raw_json().value();
//         //     std::string svalue{sraw};
//
//         //     sub_properties.emplace(skey, svalue);
//         // }
//
//         // continue;
//     }
//
//     auto raw = field.value().raw_json().value();
//     std::string value{raw};
//
//     std::cout << value << "\n";
//
//     std::pair<std::string, std::string> p;
//
//     p.first = key;
//     p.second = value;
//     //properties.push_back(p);
//
//
//
// }
