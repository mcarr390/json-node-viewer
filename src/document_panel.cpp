
#include "document_panel.hpp"
#include "imgui.h"

int renameIndexR = -1;
int renameIndexP = -1;

void document_panel::DrawPanel(std::vector<resource> resources)
{
    ImGui::Begin("Document");

    for (size_t i = 0; i < resources.size() - 1; i++)
    {
        
        ImGui::TextColored(ImVec4(0.0f, 0.4f, 0.8f, 1.0f), "{");
        
        for (int x = 0; x < resources[i].properties.size() - 1; x++)
        {
            auto& prop = resources[i].properties[x];

            if(renameIndexR != i || renameIndexP != x)
            {
                ImGui::TextColored(ImVec4(0.45f, 0.82f, 1.0f, 1.0f),"   %s", prop.first.c_str()); 
                ImGui::SameLine();
                ImGui::Text(":");
                ImGui::SameLine();

                ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.45f, 1.0f),"%s", prop.second.c_str()); 

                if(ImGui::IsItemClicked())
                {
                    renameIndexR = i;
                    renameIndexP = x;

                    std::cout << renameIndexR << "\n";
                }
            }
            if (renameIndexR == i && renameIndexP == x)
            {
                ImGui::TextColored(ImVec4(0.45f, 0.82f, 1.0f, 1.0f),"   %s", prop.first.c_str()); 
                ImGui::SameLine();
                ImGui::Text(":");
                ImGui::SameLine();
                
                if (ImGui::InputText("##edit", resources[i].editBuffer, IM_ARRAYSIZE(resources[i].editBuffer),
                             ImGuiInputTextFlags_EnterReturnsTrue))


                if(!ImGui::IsItemActive())
                {
                    renameIndexR = -1;
                    renameIndexP = -1;
                }
                
            }
            

        }
        ImGui::TextColored(ImVec4(0.0f, 0.4f, 0.8f, 1.0f), "},");
    }


    ImGui::End();
}