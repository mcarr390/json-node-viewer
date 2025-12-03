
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

void document_panel::DrawPanel(resource& resource)
{
    ImGui::Begin("Document");


    //for (size_t i = 0; i < resources.size(); i++)
    //{
    
        ImGui::TextColored(darkBlue, "{");
        
        //auto& resource = resources[i];

        for (int x = 0; x < resource.resources.size(); x++)
        {
            //bool propertyIsBeingModified = renameIndexR == i && renameIndexP == x;
            //bool propertyNotBeingModified = renameIndexR != i || renameIndexP != x;

            auto& property = resource.resources[x];

            auto key = property.resource_key.c_str();

            DrawPropertyKey(key);
            // draw as object
            if(property.scalar_values.size() == 0)
            {
                for(const auto& v : property.scalar_values)
                {
                    DrawPropertyValue(v.c_str());
                }
            }
            // draw as array
            else
            {

            }
            // auto value = property.second.c_str();

            // if(propertyNotBeingModified)
            // {
            //     DrawPropertyKey(key);
            //     DrawPropertyValue(value);

            //     if(ImGui::IsItemClicked())
            //     {
            //         StartModifying(i, x);
            //     }
            // }
            // if (propertyIsBeingModified)
            // {
            //     DrawPropertyKey(key);
                
            //     if (ImGui::InputText("##edit", editBuffer, IM_ARRAYSIZE(editBuffer),
            //                  ImGuiInputTextFlags_EnterReturnsTrue))
            //     {
            //         resources[i].properties[x].second = editBuffer;

            //         StopModifying();

            //         // reset editBuffer
            //         memset(editBuffer, 0, sizeof(editBuffer));
            //     }


            //     if(!ImGui::IsItemActive())
            //     {
            //         //StopModifying();
            //     }
                
            // }
            
        }
        ImGui::TextColored(darkBlue, "},");
    //}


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
    ImGui::SameLine();

}
