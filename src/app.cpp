#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_internal.h"

#include "app.h"
#include "style.h"
#include "document_panel.hpp"
#include "node_panel.hpp"
#include "imgui_node_editor.h"
#include "simdjson.h"
#include <filesystem>

#include <iostream>
#include <string_view>
#include <imgui_canvas.h>
#include <iostream>

app::app(ImGuiIO* io) {

    //SetFont(io);
    SetStyle();
    
    m_resource = CreateResource();

    std::cout << "App created" << std::endl;

}

resource app::CreateResource()
{
    std::cout << "CWD = " << std::filesystem::current_path() << "\n";

    using namespace simdjson;

    ondemand::parser parser;
    padded_string json = padded_string::load("complex_data.json");

    ondemand::document doc = parser.iterate(json);

    try {
        // Get the root value once
        ondemand::value root = doc.get_value();

        // Ask for the type (this returns simdjson_result<json_type>)
        auto type_result = root.type();
        if (type_result.error()) {
            std::cerr << "Failed to get JSON type: " << type_result.error() << "\n";
                        
            return resource{};
        }

        ondemand::json_type type = type_result.value();
        if (type == ondemand::json_type::object) {
            std::cout << "Top-level = OBJECT\n";
            ondemand::object obj = root.get_object();
            resource r("", obj, resource::DataType::Object);
            std::cout << "resources created" << std::endl;
            return r;
        }
        // else if (type == ondemand::json_type::array) {
        //     std::cout << "Top-level = ARRAY\n";
        //     ondemand::array arr = root.get_array();
        //     ParseAsArray(arr);
        // }
        
        else {
            std::cout << "Top-level is primitive (string/number/bool/null) - not supported\n";
        }

    }
    catch (const simdjson::simdjson_error& e) {
        std::cerr << "simdjson exception in CreateResources: " << e.what() << "\n";
    }
}

void app::SetStyle(){
    CreateDarkStyle();
}

void app::SetFont(ImGuiIO* io){
    ImFont* customFont = io->Fonts->AddFontFromFileTTF("data/fonts/JetBrainsMono-Variable.ttf", 16.0f);

    if(customFont == nullptr){
        std::cerr << "Failed to load font!" << "\n";
    }
}

void app::Run(){

    auto& io = ImGui::GetIO();

    //nodePanel.DrawPanel(resources);
    documentPanel.DrawPanel(m_resource);
}   