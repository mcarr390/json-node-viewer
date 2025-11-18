
#include "document_panel.hpp"
#include "imgui.h"

int renameIndexR = -1;
int renameIndexP = -1;

static const ImVec4 lightBlue = ImVec4(0.45f, 0.82f, 1.0f, 1.0f);
static const ImVec4 darkBlue = ImVec4(0.0f, 0.4f, 0.8f, 1.0f);
static const ImVec4 lightOrange = ImVec4(1.0f, 0.7f, 0.45f, 1.0f);

document_panel::document_panel()
{
    editBuffer[0] = '\0';
    memset(editBuffer, 0, sizeof(editBuffer));
}

void document_panel::DrawPanel(std::vector<resource>& resources)
{
    ImGui::Begin("Document");


    for (size_t i = 0; i < resources.size(); i++)
    {
    
        ImGui::TextColored(darkBlue, "{");
        
        auto& resource = resources[i];

        for (int x = 0; x < resources[i].properties.size(); x++)
        {
            bool propertyIsBeingModified = renameIndexR == i && renameIndexP == x;
            bool propertyNotBeingModified = renameIndexR != i || renameIndexP != x;

            auto& property = resources[i].properties[x];

            auto key = property.first.c_str();

            auto value = property.second.c_str();

            if(propertyNotBeingModified)
            {
                DrawPropertyKey(key);
                DrawPropertyValue(value);

                if(ImGui::IsItemClicked())
                {
                    StartModifying(i, x);
                }
            }
            if (propertyIsBeingModified)
            {
                ImGui::TextColored(lightBlue,"   %s", key); 
                ImGui::SameLine();
                ImGui::Text(":");
                ImGui::SameLine();
                
                if (ImGui::InputText("##edit", editBuffer, IM_ARRAYSIZE(editBuffer),
                             ImGuiInputTextFlags_EnterReturnsTrue))
                {
                    resources[i].properties[x].second = editBuffer;
                    std::cout << "buffer:" << editBuffer << "\n";
                    std::cout << "resources[i].properties[x].second:" << resources[i].properties[x].second << "\n";

                    StopModifying();
                    memset(editBuffer, 0, sizeof(editBuffer));
                }


                if(!ImGui::IsItemActive())
                {
                    //StopModifying();
                }
                
            }
            
        }
        ImGui::TextColored(darkBlue, "},");
    }


    ImGui::End();
}

void document_panel::StartModifying(size_t i, int x)
{
    renameIndexR = i;
    renameIndexP = x;
}

void document_panel::StopModifying()
{
    renameIndexR = -1;
    renameIndexP = -1;
}

void document_panel::DrawPropertyValue(const char *value)
{
    ImGui::SameLine();
    ImGui::TextColored(lightOrange, "%s", value);

}

void document_panel::DrawPropertyKey(const char *key)
{
    ImGui::TextColored(lightBlue, "   %s", key);
    ImGui::SameLine();
    ImGui::Text(":");

}
