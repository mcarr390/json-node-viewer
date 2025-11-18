#pragma once

#include "imgui.h"
#include "imgui_node_editor.h"
#include "resource.hpp"

namespace ed = ax::NodeEditor;

struct LinkInfo
    {
        ed::LinkId Id;
        ed::PinId  InputId;
        ed::PinId  OutputId;
    };

class node_panel
{
public: 
    node_panel();
    ~node_panel();

    void DrawPanel(std::vector<resource>& resources);

private:
    ed::EditorContext*  m_Context = nullptr;   // keep one context
    bool                 m_FirstFrame = true;    // Flag set for first frame only, some action need to be executed once.
    ImVector<LinkInfo>   m_Links;                // List of live links. It is dynamic unless you want to create read-only view over nodes.
    int                  m_NextLinkId = 100; 

};