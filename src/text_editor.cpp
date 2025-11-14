#include <iostream>

#include <fmt/format.h>
#include <imgui.h>
#include <implot.h>

#include "text_editor.hpp"

void TextEditor::Draw(std::string_view label)
{
    constexpr static auto windowFlags =
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar;
    constexpr static auto windowSize = ImVec2(1280.0f, 720.0f);
    constexpr static auto windowPos = ImVec2(0.0f, 0.0f);

    ImGui::SetNextWindowSize(windowSize);
    ImGui::SetNextWindowPos(windowPos);

    ImGui::Begin(label.data(), nullptr, windowFlags);

    DrawMenu();
    DrawContent();
    DrawInfo();

    ImGui::End();

}

void TextEditor::DrawMenu()
{
    const auto ctrl_pressed = ImGui::IsKeyPressed(ImGuiKey_LeftCtrl) || ImGui::IsKeyPressed(ImGuiKey_LeftCtrl);

    const auto s_pressed = ImGui::IsKeyPressed(ImGuiKey_S);
    const auto l_pressed = ImGui::IsKeyPressed(ImGuiKey_L);
 



    if(ImGui::Button("Save") || (ctrl_pressed && s_pressed))
    {
        ImGui::OpenPopup("Save File");
    }

    ImGui::SameLine();

    if(ImGui::Button("Load") || (ctrl_pressed && l_pressed))
    {
        ImGui::OpenPopup("Load File");
    }

    ImGui::SameLine();

    if(ImGui::Button("Clear"))
    {
        std::memset(textBuffer, 0, bufferSize);
    }

    DrawSavePopup();
    DrawLoadPopup();
}

void TextEditor::DrawSavePopup()
{
    static char saveFilenameBuffer[256] = "text.txt";

    const auto esc_pressed = ImGui::IsKeyPressed(ImGuiKey_Escape);


    if(ImGui::BeginPopupModal("Save File"))
    {
        ImGui::InputText("Filename",
                        saveFilenameBuffer,
                        sizeof(saveFilenameBuffer));

        if(ImGui::Button("Save"))
        {
            SaveToFile(saveFilenameBuffer);
            currentFilename = saveFilenameBuffer;
            ImGui::CloseCurrentPopup();
        }

        ImGui::SameLine();

        if(ImGui::Button("Cancel") || (esc_pressed))
        {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}

void TextEditor::DrawLoadPopup()
{
    static char loadFilenameBuffer[256] = "text.txt";

    const auto esc_pressed = ImGui::IsKeyPressed(ImGuiKey_Escape);


    if(ImGui::BeginPopupModal("Load File"))
    {
        ImGui::InputText("Filename",
                        loadFilenameBuffer,
                        sizeof(loadFilenameBuffer));

        if(ImGui::Button("Load"))
        {
            LoadFromFile(loadFilenameBuffer);
            currentFilename = loadFilenameBuffer;
            ImGui::CloseCurrentPopup();
        }

        ImGui::SameLine();

        if(ImGui::Button("Cancel") || (esc_pressed))
        {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}

void TextEditor::DrawContent()
{

}

void TextEditor::DrawInfo()
{
    
}

void TextEditor::SaveToFile(std::string_view filename)
{

}
void TextEditor::LoadFromFile(std::string_view filename)
{
    
}

std::string TextEditor::GetFileExtension(std::string filename)
{
    return "";
}

void render_text_editor(TextEditor &window_obj){

    window_obj.Draw("Label");
 }