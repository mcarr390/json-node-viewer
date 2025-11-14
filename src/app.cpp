#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_internal.h"

#include "app.h"
#include "style.h"
#include "imgui_node_editor.h"
#include <imgui_canvas.h>
#include <iostream>

#include "simdjson.h"

static void DrawScale(const ImVec2& from, const ImVec2& to, float majorUnit, float minorUnit, float labelAlignment, float sign = 1.0f)
{
    auto drawList  = ImGui::GetWindowDrawList();
    auto direction = (to - from) * ImInvLength(to - from, 0.0f);
    auto normal    = ImVec2(-direction.y, direction.x);
    auto distance  = sqrtf(ImLengthSqr(to - from));

    if (ImDot(direction, direction) < FLT_EPSILON)
        return;

    auto minorSize = 5.0f;
    auto majorSize = 10.0f;
    auto labelDistance = 8.0f;

    drawList->AddLine(from, to, IM_COL32(255, 255, 255, 255));

    auto p = from;
    for (auto d = 0.0f; d <= distance; d += minorUnit, p += direction * minorUnit)
        drawList->AddLine(p - normal * minorSize, p + normal * minorSize, IM_COL32(255, 255, 255, 255));

    for (auto d = 0.0f; d <= distance + majorUnit; d += majorUnit)
    {
        p = from + direction * d;

        drawList->AddLine(p - normal * majorSize, p + normal * majorSize, IM_COL32(255, 255, 255, 255));

        if (d == 0.0f)
            continue;

        char label[16];
        snprintf(label, 15, "%g", d * sign);
        auto labelSize = ImGui::CalcTextSize(label);

        auto labelPosition    = p + ImVec2(fabsf(normal.x), fabsf(normal.y)) * labelDistance;
        auto labelAlignedSize = ImDot(labelSize, direction);
        labelPosition += direction * (-labelAlignedSize + labelAlignment * labelAlignedSize * 2.0f);
        labelPosition = ImFloor(labelPosition + ImVec2(0.5f, 0.5f));

        drawList->AddText(labelPosition, IM_COL32(255, 255, 255, 255), label);
    }
}

static bool Splitter(bool split_vertically, float thickness, float* size1, float* size2, float min_size1, float min_size2, float splitter_long_axis_size = -1.0f)
{
    using namespace ImGui;
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;
    ImGuiID id = window->GetID("##Splitter");
    ImRect bb;
    bb.Min = window->DC.CursorPos + (split_vertically ? ImVec2(*size1, 0.0f) : ImVec2(0.0f, *size1));
    bb.Max = bb.Min + CalcItemSize(split_vertically ? ImVec2(thickness, splitter_long_axis_size) : ImVec2(splitter_long_axis_size, thickness), 0.0f, 0.0f);
    return SplitterBehavior(bb, id, split_vertically ? ImGuiAxis_X : ImGuiAxis_Y, size1, size2, min_size1, min_size2, 0.0f);
}

#include "simdjson.h"
#include <iostream>



app::app() {
    std::cout << "App created" << std::endl;
    ed::Config config;
    config.SettingsFile = "Simple.json";
    m_Context = ed::CreateEditor(&config);

    using namespace simdjson;

    ondemand::parser parser;
    padded_string json = padded_string::load("resources_2.json");
    ondemand::document doc = parser.iterate(json);

    // Top-level is an object: { "Resources": [...] }
    ondemand::array resourcesArray = doc["Resources"];

    std::vector<resource> resourceVec;

    for (ondemand::object res : resourcesArray) {

        resource r;
        
        r.name                     = res["name"].get_string().value();
        r.category                 = res["category"].get_string().value();
        r.type                     = res["type"].get_string().value();
        int64_t basevalue          = res["basevalue"].get_int64();
        int64_t weight             = res["weight"].get_int64();
        int64_t decayrate          = res["decayrate"].get_int64();
        //ondemand::array consumes   = res["consumes"].get_array();

        
        std::cout << "parsed name: " << r.name << "\n";

        resources.push_back(r);

        
        // "consumes" is an object; you can inspect it if you want:
        // ondemand::object consumes = res["consumes"].get_object();

        // for(ondemand::value f : consumes)
        // {
        //     std::string_view s = s.une
        // }
    }

}



app::~app(){
    std::cout<< "App destroyed" << std::endl;
    if (m_Context) { ed::DestroyEditor(m_Context); m_Context = nullptr; }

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
    DisplayResourceNodes(io);
    //BasicInteractionNodes(io);

}

void app::DisplayResourceNodes(ImGuiIO &io)
{

    ImGui::Text("FPS: %.2f (%.2gms)", io.Framerate, io.Framerate ? 1000.0f / io.Framerate : 0.0f);

    ImGui::Separator();

    ed::SetCurrentEditor(m_Context);

    // Start interaction with editor.
    ed::Begin("My Editor", ImVec2(0.0, 0.0f));

    int uniqueId = 1;

    //
    // 1) Commit known data to editor
    //
    for(const auto& r : resources){
        std::cout << r.name << "\n";
    
        /* code */
        // Submit Node A
        ed::NodeId nodeA_Id = uniqueId++;
        ed::PinId nodeA_InputPinId = uniqueId++;
        ed::PinId nodeA_OutputPinId = uniqueId++;

    
    
        if (m_FirstFrame)
            ed::SetNodePosition(nodeA_Id, ImVec2(10 * uniqueId, 10 * uniqueId));
            
        ed::BeginNode(nodeA_Id);
        
        ImGui::Text(r.name.c_str());
        ed::BeginPin(nodeA_InputPinId, ed::PinKind::Input);
        ImGui::Text("-> In");
        ed::EndPin();
        ImGui::SameLine();
        ed::BeginPin(nodeA_OutputPinId, ed::PinKind::Output);
        ImGui::Text("Out ->");
        ed::EndPin();
        ed::EndNode();

        
    }

    

    // Submit Node B
    // ed::NodeId nodeB_Id = uniqueId++;
    // ed::PinId nodeB_InputPinId1 = uniqueId++;
    // ed::PinId nodeB_InputPinId2 = uniqueId++;
    // ed::PinId nodeB_OutputPinId = uniqueId++;

    // if (m_FirstFrame)
    //     ed::SetNodePosition(nodeB_Id, ImVec2(210, 60));
    // ed::BeginNode(nodeB_Id);
    // ImGui::Text("Node B");
    // ImGui::BeginGroup();
    // ed::BeginPin(nodeB_InputPinId1, ed::PinKind::Input);
    // ImGui::Text("-> In1");
    // ed::EndPin();
    // ed::BeginPin(nodeB_InputPinId2, ed::PinKind::Input);
    // ImGui::Text("-> In2");
    // ed::EndPin();
    // ImGui::EndGroup();
    // ImGui::SameLine();
    // ImGui::BeginGroup();
    // ed::BeginPin(nodeB_OutputPinId, ed::PinKind::Output);
    // ImGui::Text("Out ->");
    // ed::EndPin();
    // ImGui::EndGroup();
    // ed::EndNode();

    // Submit Links
    for (auto &linkInfo : m_Links)
        ed::Link(linkInfo.Id, linkInfo.InputId, linkInfo.OutputId);

    //
    // 2) Handle interactions
    //

    // Handle creation action, returns true if editor want to create new object (node or link)
    if (ed::BeginCreate())
    {
        ed::PinId inputPinId, outputPinId;
        if (ed::QueryNewLink(&inputPinId, &outputPinId))
        {
            // QueryNewLink returns true if editor want to create new link between pins.
            //
            // Link can be created only for two valid pins, it is up to you to
            // validate if connection make sense. Editor is happy to make any.
            //
            // Link always goes from input to output. User may choose to drag
            // link from output pin or input pin. This determine which pin ids
            // are valid and which are not:
            //   * input valid, output invalid - user started to drag new ling from input pin
            //   * input invalid, output valid - user started to drag new ling from output pin
            //   * input valid, output valid   - user dragged link over other pin, can be validated

            if (inputPinId && outputPinId) // both are valid, let's accept link
            {
                // ed::AcceptNewItem() return true when user release mouse button.
                if (ed::AcceptNewItem())
                {
                    // Since we accepted new link, lets add one to our list of links.
                    m_Links.push_back({ed::LinkId(m_NextLinkId++), inputPinId, outputPinId});

                    // Draw new link.
                    ed::Link(m_Links.back().Id, m_Links.back().InputId, m_Links.back().OutputId);
                }

                // You may choose to reject connection between these nodes
                // by calling ed::RejectNewItem(). This will allow editor to give
                // visual feedback by changing link thickness and color.
            }
        }
    }
    ed::EndCreate(); // Wraps up object creation action handling.

    // Handle deletion action
    if (ed::BeginDelete())
    {
        // There may be many links marked for deletion, let's loop over them.
        ed::LinkId deletedLinkId;
        while (ed::QueryDeletedLink(&deletedLinkId))
        {
            // If you agree that link can be deleted, accept deletion.
            if (ed::AcceptDeletedItem())
            {
                // Then remove link from your data.
                for (auto &link : m_Links)
                {
                    if (link.Id == deletedLinkId)
                    {
                        m_Links.erase(&link);
                        break;
                    }
                }
            }

            // You may reject link deletion by calling:
            // ed::RejectDeletedItem();
        }
    }
    ed::EndDelete(); // Wrap up deletion action

    // End of interaction with editor.
    ed::End();

    if (m_FirstFrame)
        ed::NavigateToContent(0.0f);

    ed::SetCurrentEditor(nullptr);

    m_FirstFrame = false;
}

void app::CanvasExample(ImGuiIO &io){
    ImGui::Text("FPS: %.2f (%.2gms)", io.Framerate, io.Framerate ? 1000.0f / io.Framerate : 0.0f);


    ImGui::Separator();

    auto availableRegion = ImGui::GetContentRegionAvail();

    static float s_SplitterSize     = 6.0f;
    static float s_SplitterArea     = 0.0f;
    static float s_LeftPaneSize     = 0.0f;
    static float s_RightPaneSize    = 0.0f;

    if (s_SplitterArea != availableRegion.x)
    {
        if (s_SplitterArea == 0.0f)
        {
            s_SplitterArea     = availableRegion.x;
            s_LeftPaneSize     = ImFloor(availableRegion.x * 0.25f);
            s_RightPaneSize    = availableRegion.x - s_LeftPaneSize - s_SplitterSize;
        }
        else
        {
            auto ratio = availableRegion.x / s_SplitterArea;
            s_SplitterArea     = availableRegion.x;
            s_LeftPaneSize     = s_LeftPaneSize * ratio;
            s_RightPaneSize    = availableRegion.x - s_LeftPaneSize - s_SplitterSize;
        }
    }

    static ImGuiEx::Canvas canvas;
    static ImVec2 drawStartPoint;
    static bool isDragging = false;
    static ImRect panelRect;

    Splitter(true, s_SplitterSize, &s_LeftPaneSize, &s_RightPaneSize, 100.0f, 100.0f);

    auto canvasRect = canvas.Rect();
    auto viewRect = canvas.ViewRect();
    auto viewOrigin = canvas.ViewOrigin();
    auto viewScale = canvas.ViewScale();

    ImGui::BeginChild("##top", ImVec2(s_LeftPaneSize, -1), false, ImGuiWindowFlags_NoScrollWithMouse);

    ImGui::TextUnformatted("Rect:");
    ImGui::BeginColumns("rect", 2, ImGuiOldColumnFlags_NoBorder);
    ImGui::SetColumnWidth(0, ImGui::CalcTextSize("\t\tL: 0000.00\t").x);
    ImGui::Text("\tL: %.2f", canvasRect.Min.x);       ImGui::NextColumn();
    ImGui::Text("\tT: %.2f", canvasRect.Min.y);       ImGui::NextColumn();
    ImGui::Text("\tR: %.2f", canvasRect.Max.x);       ImGui::NextColumn();
    ImGui::Text("\tB: %.2f", canvasRect.Max.y);       ImGui::NextColumn();
    ImGui::Text("\tW: %.2f", canvasRect.GetWidth());  ImGui::NextColumn();
    ImGui::Text("\tH: %.2f", canvasRect.GetHeight()); ImGui::NextColumn();
    ImGui::EndColumns();

    ImGui::TextUnformatted("View Rect:");
    ImGui::BeginColumns("viewrect", 2, ImGuiOldColumnFlags_NoBorder);
    ImGui::SetColumnWidth(0, ImGui::CalcTextSize("\t\tL: 0000.00\t").x);
    ImGui::Text("\tL: %.2f", viewRect.Min.x);       ImGui::NextColumn();
    ImGui::Text("\tT: %.2f", viewRect.Min.y);       ImGui::NextColumn();
    ImGui::Text("\tR: %.2f", viewRect.Max.x);       ImGui::NextColumn();
    ImGui::Text("\tB: %.2f", viewRect.Max.y);       ImGui::NextColumn();
    ImGui::Text("\tW: %.2f", viewRect.GetWidth());  ImGui::NextColumn();
    ImGui::Text("\tH: %.2f", viewRect.GetHeight()); ImGui::NextColumn();
    ImGui::EndColumns();

    ImGui::TextUnformatted("Origin:");
    ImGui::Indent();
    auto originChanged = false;
    ImGui::PushItemWidth(-ImGui::GetStyle().IndentSpacing);
    originChanged |= ImGui::DragFloat("##originx", &viewOrigin.x, 1.0f);
    originChanged |= ImGui::DragFloat("##originy", &viewOrigin.y, 1.0f);
    if (originChanged) canvas.SetView(viewOrigin, viewScale);
    ImGui::PopItemWidth();
    ImGui::Unindent();

    ImGui::TextUnformatted("Scale:");
    ImGui::Indent();
    ImGui::PushItemWidth(-ImGui::GetStyle().IndentSpacing);
    if (ImGui::DragFloat("##scale", &viewScale, 0.01f, 0.01f, 15.0f))
        canvas.SetView(viewOrigin, viewScale);
    ImGui::PopItemWidth();
    ImGui::Unindent();

    ImGui::Separator();

    if (ImGui::Button("Center over Panel", ImVec2(s_LeftPaneSize, 0)))
        canvas.CenterView(panelRect.GetCenter());

    if (ImGui::Button("Center and zoom to Panel", ImVec2(s_LeftPaneSize, 0)))
        canvas.CenterView(panelRect);

    ImGui::TextUnformatted("Panel Rect:");
    ImGui::BeginColumns("panelrect", 2, ImGuiOldColumnFlags_NoBorder);
    ImGui::SetColumnWidth(0, ImGui::CalcTextSize("\t\tL: 0000.00\t").x);
    ImGui::Text("\tL: %.2f", panelRect.Min.x);       ImGui::NextColumn();
    ImGui::Text("\tT: %.2f", panelRect.Min.y);       ImGui::NextColumn();
    ImGui::Text("\tR: %.2f", panelRect.Max.x);       ImGui::NextColumn();
    ImGui::Text("\tB: %.2f", panelRect.Max.y);       ImGui::NextColumn();
    ImGui::Text("\tW: %.2f", panelRect.GetWidth());  ImGui::NextColumn();
    ImGui::Text("\tH: %.2f", panelRect.GetHeight()); ImGui::NextColumn();
    ImGui::EndColumns();

    ImGui::EndChild();

    ImGui::SameLine(0.0f, s_SplitterSize);


    if (canvas.Begin("##mycanvas", ImVec2(s_RightPaneSize, 0.0f)))
    {
        //auto drawList = ImGui::GetWindowDrawList();

        if ((isDragging || ImGui::IsItemHovered()) && ImGui::IsMouseDragging(1, 0.0f))
        {
            if (!isDragging)
            {
                isDragging = true;
                drawStartPoint = viewOrigin;
            }

            canvas.SetView(drawStartPoint + ImGui::GetMouseDragDelta(1, 0.0f) * viewScale, viewScale);
        }
        else if (isDragging)
            isDragging = false;

        viewRect = canvas.ViewRect();

        if (viewRect.Max.x > 0.0f)
            DrawScale(ImVec2(0.0f, 0.0f), ImVec2(viewRect.Max.x, 0.0f), 100.0f, 10.0f, 0.6f);
        if (viewRect.Min.x < 0.0f)
            DrawScale(ImVec2(0.0f, 0.0f), ImVec2(viewRect.Min.x, 0.0f), 100.0f, 10.0f, 0.6f, -1.0f);
        if (viewRect.Max.y > 0.0f)
            DrawScale(ImVec2(0.0f, 0.0f), ImVec2(0.0f, viewRect.Max.y), 100.0f, 10.0f, 0.6f);
        if (viewRect.Min.y < 0.0f)
            DrawScale(ImVec2(0.0f, 0.0f), ImVec2(0.0f, viewRect.Min.y), 100.0f, 10.0f, 0.6f, -1.0f);

        ImGui::Text("Hovered:     %d", ImGui::IsItemHovered() ? 1 : 0);

        ImGui::TextUnformatted("Hello World!");

        ImGui::Bullet();

        ImGui::Button("Panel", ImVec2(s_RightPaneSize * 0.75f, availableRegion.y * 0.5f) * 0.5f);
        panelRect.Min = ImGui::GetItemRectMin();
        panelRect.Max = ImGui::GetItemRectMax();

        canvas.End();
    }

}

void app::BasicInteractionNodes(ImGuiIO &io)
{

    ImGui::Text("FPS: %.2f (%.2gms)", io.Framerate, io.Framerate ? 1000.0f / io.Framerate : 0.0f);

    ImGui::Separator();

    ed::SetCurrentEditor(m_Context);

    // Start interaction with editor.
    ed::Begin("My Editor", ImVec2(0.0, 0.0f));

    int uniqueId = 1;

    //
    // 1) Commit known data to editor
    //
    for (size_t i = 0; i < 1; i++)
    {
        /* code */
        // Submit Node A
        ed::NodeId nodeA_Id = uniqueId++;
        ed::PinId nodeA_InputPinId = uniqueId++;
        ed::PinId nodeA_OutputPinId = uniqueId++;

    
    
        if (m_FirstFrame){
            ed::SetNodePosition(nodeA_Id, ImVec2(10 , 10 ));
            std::cout << "First frame" << "\n";
        }
            
        ed::BeginNode(nodeA_Id);
        
        ImGui::Text("Node A");
        ed::BeginPin(nodeA_InputPinId, ed::PinKind::Input);
        ImGui::Text("-> In");
        ed::EndPin();
        ImGui::SameLine();
        ed::BeginPin(nodeA_OutputPinId, ed::PinKind::Output);
        ImGui::Text("Out ->");
        ed::EndPin();
        ed::EndNode();

        
    }

    

    // Submit Node B
    // ed::NodeId nodeB_Id = uniqueId++;
    // ed::PinId nodeB_InputPinId1 = uniqueId++;
    // ed::PinId nodeB_InputPinId2 = uniqueId++;
    // ed::PinId nodeB_OutputPinId = uniqueId++;

    // if (m_FirstFrame)
    //     ed::SetNodePosition(nodeB_Id, ImVec2(210, 60));
    // ed::BeginNode(nodeB_Id);
    // ImGui::Text("Node B");
    // ImGui::BeginGroup();
    // ed::BeginPin(nodeB_InputPinId1, ed::PinKind::Input);
    // ImGui::Text("-> In1");
    // ed::EndPin();
    // ed::BeginPin(nodeB_InputPinId2, ed::PinKind::Input);
    // ImGui::Text("-> In2");
    // ed::EndPin();
    // ImGui::EndGroup();
    // ImGui::SameLine();
    // ImGui::BeginGroup();
    // ed::BeginPin(nodeB_OutputPinId, ed::PinKind::Output);
    // ImGui::Text("Out ->");
    // ed::EndPin();
    // ImGui::EndGroup();
    // ed::EndNode();

    // Submit Links
    for (auto &linkInfo : m_Links)
        ed::Link(linkInfo.Id, linkInfo.InputId, linkInfo.OutputId);

    //
    // 2) Handle interactions
    //

    // Handle creation action, returns true if editor want to create new object (node or link)
    if (ed::BeginCreate())
    {
        ed::PinId inputPinId, outputPinId;
        if (ed::QueryNewLink(&inputPinId, &outputPinId))
        {
            // QueryNewLink returns true if editor want to create new link between pins.
            //
            // Link can be created only for two valid pins, it is up to you to
            // validate if connection make sense. Editor is happy to make any.
            //
            // Link always goes from input to output. User may choose to drag
            // link from output pin or input pin. This determine which pin ids
            // are valid and which are not:
            //   * input valid, output invalid - user started to drag new ling from input pin
            //   * input invalid, output valid - user started to drag new ling from output pin
            //   * input valid, output valid   - user dragged link over other pin, can be validated

            if (inputPinId && outputPinId) // both are valid, let's accept link
            {
                // ed::AcceptNewItem() return true when user release mouse button.
                if (ed::AcceptNewItem())
                {
                    // Since we accepted new link, lets add one to our list of links.
                    m_Links.push_back({ed::LinkId(m_NextLinkId++), inputPinId, outputPinId});

                    // Draw new link.
                    ed::Link(m_Links.back().Id, m_Links.back().InputId, m_Links.back().OutputId);
                }

                // You may choose to reject connection between these nodes
                // by calling ed::RejectNewItem(). This will allow editor to give
                // visual feedback by changing link thickness and color.
            }
        }
    }
    ed::EndCreate(); // Wraps up object creation action handling.

    // Handle deletion action
    if (ed::BeginDelete())
    {
        // There may be many links marked for deletion, let's loop over them.
        ed::LinkId deletedLinkId;
        while (ed::QueryDeletedLink(&deletedLinkId))
        {
            // If you agree that link can be deleted, accept deletion.
            if (ed::AcceptDeletedItem())
            {
                // Then remove link from your data.
                for (auto &link : m_Links)
                {
                    if (link.Id == deletedLinkId)
                    {
                        m_Links.erase(&link);
                        break;
                    }
                }
            }

            // You may reject link deletion by calling:
            // ed::RejectDeletedItem();
        }
    }
    ed::EndDelete(); // Wrap up deletion action


    // End of interaction with editor.
    ed::End();

    if (m_FirstFrame)
    {
        ed::NavigateToContent(0.0f);
        std::cout << "navigated to content" << "\n";
    }

    ed::SetCurrentEditor(nullptr);

    m_FirstFrame = false;
}

