#include "resource.hpp"
#include <string>

resource::resource(ondemand::object& jsonItem){

    //std::cout << jsonItem << "\n";

    //rawJsonString = std::string{ jsonItem.raw_json().value() };

    for(ondemand::field f : jsonItem){
        auto k = f.unescaped_key().value();
        std::string key{k};

        auto t = f.value().type().value();

        if(t == ondemand::json_type::object){

            ondemand::object obj = f.value().get_object().value();


            for(ondemand::field sf : obj){
                auto sk = sf.unescaped_key().value();
                std::string skey{sk};

                auto sraw = sf.value().raw_json().value();
                std::string svalue{sraw};

                sub_properties.emplace(skey, svalue);
            }

            continue;
        }

        auto raw = f.value().raw_json().value();
        std::string value{raw};

        std::cout << value << "\n";

        std::pair<std::string, std::string> p;
        
        p.first = key;
        p.second = value;
        properties.push_back(p);
    }


}