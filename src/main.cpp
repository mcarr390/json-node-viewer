#include <cstdint>
#include <filesystem>

#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_opengl3_loader.h"
#include <imgui.h>
#include <imgui_internal.h>
#include "implot.h"
#include "app.h"

#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>

#include "file_explorer.hpp"
#include "text_editor.hpp"

#if defined(_MSC_VER) && (_MSC_VER >= 1900) &&                                 \
    !defined(IMGUI_DISABLE_WIN32_FUNCTIONS)
#pragma comment(lib, "legacy_stdio_definitions")
#endif

constexpr auto WINDOW_WIDTH = std::uint32_t{1280};
constexpr auto WINDOW_HEIGHT = std::uint32_t{720};

namespace fs = std::filesystem;

static void glfw_error_callback(int error, const char *description);

void start_cycle()
{
    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
}

void end_cycle(GLFWwindow *const window)
{
    const auto clear_color =
        ImVec4(30.0F / 255.0F, 30.0F / 255.0F, 30.0F / 255.0F, 1.00f);
    int display_w = 0;
    int display_h = 0;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(clear_color.x * clear_color.w,
                 clear_color.y * clear_color.w,
                 clear_color.z * clear_color.w,
                 clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}
void SetupDockLayout()
{
    ImGui::DockBuilderRemoveNode(ImGui::GetID("MyDockSpace")); // clear
    ImGui::DockBuilderAddNode(ImGui::GetID("MyDockSpace"), ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(ImGui::GetID("MyDockSpace"), ImGui::GetMainViewport()->WorkSize);

    ImGuiID dock_main_id = ImGui::GetID("MyDockSpace");
    ImGuiID dock_id_left;
    ImGuiID dock_id_bottom;

    // Split main space into left (20%) and right (80%)
    ImGui::DockBuilderSplitNode(dock_main_id, ImGuiDir_Left, 0.2f, &dock_id_left, &dock_main_id);
    // Split remaining main space into center (70%) and bottom (30%)
    ImGui::DockBuilderSplitNode(dock_main_id, ImGuiDir_Down, 0.3f, &dock_id_bottom, &dock_main_id);

    ImGui::DockBuilderDockWindow("File Explorer", dock_id_left);
    ImGui::DockBuilderDockWindow("Log", dock_id_bottom);
    ImGui::DockBuilderDockWindow("Editor", dock_main_id);

    ImGui::DockBuilderFinish(ImGui::GetID("MyDockSpace"));
}
void DrawMainDockSpace()
{
    ImGuiWindowFlags window_flags =
        ImGuiWindowFlags_MenuBar |
        ImGuiWindowFlags_NoDocking |
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoNavFocus;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::Begin("MainDockSpace", nullptr, window_flags);
    ImGui::PopStyleVar(2);

    // This is your dockspace
    ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
    ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;
    ImGui::DockSpace(dockspace_id, ImVec2(0,0), dockspace_flags);

    // But only build the layout once
    static bool first_time = true;
    if (first_time)
    {
        first_time = false;
        SetupDockLayout();
    }


    ImGui::End();
}

void DrawDocumentPanel(std::vector<resource> resources)
{
    ImGui::Begin("Document");

    static ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;

// (1) Using SetNextItemAllowOverlap()
    // (2) Using the Selectable() override that takes "bool* p_selected" parameter, the bool value is toggled automatically.
    static bool selected[3] = { false, false, false };
    ImGui::SetNextItemAllowOverlap(); ImGui::Selectable("main.c", &selected[0]); ImGui::SameLine(); ImGui::SmallButton("Link 1");
    ImGui::SetNextItemAllowOverlap(); ImGui::Selectable("Hello.cpp", &selected[1]); ImGui::SameLine(); ImGui::SmallButton("Link 2");
    ImGui::SetNextItemAllowOverlap(); ImGui::Selectable("Hello.h", &selected[2]); ImGui::SameLine(); ImGui::SmallButton("Link 3");
    static char text[1024 * 16] =
                "/*\n"
                " The Pentium F00F bug, shorthand for F0 0F C7 C8,\n"
                " the hexadecimal encoding of one offending instruction,\n"
                " more formally, the invalid operand with locked CMPXCHG8B\n"
                " instruction bug, is a design flaw in the majority of\n"
                " Intel Pentium, Pentium MMX, and Pentium OverDrive\n"
                " processors (all in the P5 microarchitecture).\n"
                "*/\n\n"
                "label:\n"
                "\tlock cmpxchg8b eax\n";

    for (size_t i = 0; i < resources.size() - 1; i++)
    {
        /* code */
        //ImGui::Text(resources[i].rawJsonString.c_str());
        // "    "name": "
        //std::cout << "size is " << resources[0].properties.at("name") << "\n";
        ImGui::TextColored(ImVec4(0.0f, 0.4f, 0.8f, 1.0f), "{");
        //ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Yellow");
        //ImGui::Text("{");

        // dark orange ImVec4(1.0f, 0.5f, 0.2f, 1.0f)
        // light orange ImVec4(1.0f, 0.7f, 0.45f, 1.0f)

        // light blue ImVec4(0.45f, 0.82f, 1.0f, 1.0f)
        // dark blue ImVec4(0.0f, 0.4f, 0.8f, 1.0f)

        for(const auto& prop : resources[i].properties)
        {

            // key
            ImGui::TextColored(ImVec4(0.45f, 0.82f, 1.0f, 1.0f),"   %s", prop.first.c_str()); 
            ImGui::SameLine();
            ImGui::Text(":");
            ImGui::SameLine();
            // value
            ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.45f, 1.0f),"%s", prop.second.c_str()); 


        }
        ImGui::TextColored(ImVec4(0.0f, 0.4f, 0.8f, 1.0f), "},");


        // ImGui::SameLine();

        // // editable value
        // ImGui::PushID(i);                   // unique ID per resource
        // ImGui::SetNextItemWidth(150.0f);    // so it doesn't eat the whole line
        // ImGui::SmallButton("Name");  // from imgui_stdlib.h
        // ImGui::PopID();

        // // trailing comma
        // //ImGui::SameLine();
        // //ImGui::Text("\"name\":");

        // ImGui::Text(",");
    }

    

    
    // ImGui::InputTextMultiline("##source",
    //      resources[0].rawJsonString.c_str(),
    //       IM_ARRAYSIZE(resources[0].rawJsonString.c_str()),
    //        ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16),
    //         flags);
    ImGui::End();
}

void DrawLogPanel()
{
    ImGui::Begin("Log");
    ImGui::TextWrapped("decayrate: 1 weight: 1 type: craftable basevalue: 1 category: Crafting Materials name: Leather Grip consumes: { Wood: 1 } take a look at the consumes. This is an object of its own. So when I am iterating over the jsons properties I need to treat this property differently. Is there any methods I can use to check and see that this particular value is an object and not a simple string and handle it differently?");
    ImGui::End();
}

void DrawCenterPanel(app& myApp)
{
    ImGui::Begin("Editor");
    myApp.Run();
    // ...
    ImGui::End();
}



int main(int, char **)
{
    // Setup window
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
    {
        return 1;
    }

    // Decide GL+GLSL versions
#if defined(IMGUI_IMPL_OPENGL_ES2)
    // GL ES 2.0 + GLSL 100
    const char *glsl_version = "#version 100";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(__APPLE__)
    // GL 3.2 + GLSL 150
    const char *glsl_version = "#version 150";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // 3.2+ only
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on Mac
#else
    // GL 3.0 + GLSL 130
    const char *glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

    // Create window with graphics context
    auto *window = glfwCreateWindow(static_cast<std::int32_t>(WINDOW_WIDTH),
                                    static_cast<std::int32_t>(WINDOW_HEIGHT),
                                    "Gui",
                                    nullptr,
                                    nullptr);
    if (window == nullptr)
    {
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImPlot::CreateContext();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    auto &style = ImGui::GetStyle();
    style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(1.0, 1.0, 1.0, 1.0);
    style.Colors[ImGuiCol_TableBorderLight] = ImVec4(1.0, 1.0, 1.0, 1.0);

    app myApp;
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    myApp.SetFont(&io);
    myApp.SetStyle();
    const auto& resources = myApp.CreateResources();


    FileExplorer file_explorer_window_obj;
    TextEditor text_editor_window_obj;

    while (!glfwWindowShouldClose(window))
    {
        start_cycle();

        ImGui::NewFrame();
        //render(window_obj);
        //render_text_editor(text_editor_window_obj);
        DrawMainDockSpace();
        DrawLogPanel();
        DrawCenterPanel(myApp);
        DrawDocumentPanel(resources);
        //myApp.Run();
        ImGui::Render();

        end_cycle(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

void glfw_error_callback(int error, const char *description)
{
    fprintf(stderr, "Glfw Error %d: %s\n", error, description);
}
