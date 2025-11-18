#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_internal.h"

#include "app.h"
#include "style.h"
#include "document_panel.hpp"
#include "node_panel.hpp"
#include "imgui_node_editor.h"
#include "simdjson.h"

#include <iostream>
#include <string_view>
#include <imgui_canvas.h>
#include <iostream>

app::app(ImGuiIO* io) {

    SetFont(io);
    SetStyle();
    
    CreateResources();

    std::cout << "App created" << std::endl;

}

void app::CreateResources()
{
    using namespace simdjson;

    ondemand::parser parser;
    padded_string json = padded_string::load("resources_2.json");
    ondemand::document doc = parser.iterate(json);

    // Top-level is an object: { "Resources": [...] }
    ondemand::array resourcesArray = doc["Resources"];

    for (ondemand::object res : resourcesArray)
    {

        ondemand::object &jsonItem = res;

        resource r(jsonItem);

        resources.push_back(r);

    }
}

void app::SetStyle(){
    CreateDarkStyle();
}

void app::SetFont(ImGuiIO* io){
    ImFont* customFont = io->Fonts->AddFontFromFileTTF("../fonts/JetBrainsMono-Variable.ttf", 16.0f);

    if(customFont == nullptr){
        std::cerr << "Failed to load font!" << "\n";
    }
}

void app::Run(){

    auto& io = ImGui::GetIO();

    nodePanel.DrawPanel(resources);
    documentPanel.DrawPanel(resources);
}









    


    