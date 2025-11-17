#include "imgui.h"
#include "imgui_node_editor.h"
#include "resource.hpp"

#include <string_view>
#include <vector>
struct ImGuiIO;           // forward declaration (ok for ptr/ref)
namespace ed = ax::NodeEditor;
struct LinkInfo
    {
        ed::LinkId Id;
        ed::PinId  InputId;
        ed::PinId  OutputId;
    };


class app{

public:
    app();
    ~app();

    std::vector<resource>& CreateResources();
    void DisplayResourceNodes(ImGuiIO &io, std::vector<resource> resources);

    void Init();
    void SetStyle();
    void SetFont(ImGuiIO* io);
    void Run();


private:
    void BasicInteractionNodes(ImGuiIO &io);
    void DisplayResourceNodes(ImGuiIO &io);
    void CanvasExample(ImGuiIO &io);

    std::vector<resource> resources;
    ed::EditorContext* m_Context = nullptr;   // keep one context
    bool                 m_FirstFrame = true;    // Flag set for first frame only, some action need to be executed once.
    ImVector<LinkInfo>   m_Links;                // List of live links. It is dynamic unless you want to create read-only view over nodes.
    int                  m_NextLinkId = 100; 

};


