#pragma once

#include "imgui.h"
#include "imgui_node_editor.h"
#include "resource.hpp"
#include "document_panel.hpp"
#include "node_panel.hpp"
#include <string_view>
#include <vector>
struct ImGuiIO;           // forward declaration (ok for ptr/ref)
namespace ed = ax::NodeEditor;



class app{

public:
    app(ImGuiIO* io);

    void CreateResources();

    void Init();
    void SetStyle();
    void SetFont(ImGuiIO* io);
    void Run();


private:
    void DisplayResourceNodes(ImGuiIO &io);
    void ParseAsArray(ondemand::array& resourcesArray);
    void ParseAsObject(ondemand::object& resourcesArray);

    document_panel documentPanel;
    node_panel nodePanel;
    std::vector<resource> resources;
    

};


