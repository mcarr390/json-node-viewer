#pragma once

#include <cstdint>
#include <string_view>

class TextEditor
{

public: 
    static constexpr auto bufferSize = std::size_t{1024};

public:
    TextEditor() : currentFilename({})
    {
        std::memset(textBuffer, 0, bufferSize);
    }

    void Draw(std::string_view label);

private: 
    void DrawMenu();
    void DrawContent();
    void DrawInfo();
    void DrawLoadPopup();
    void DrawSavePopup();

    void SaveToFile(std::string_view filename);
    void LoadFromFile(std::string_view filename);
    std::string GetFileExtension(std::string filename);

private:
    char textBuffer[bufferSize];
    std::string currentFilename;

};

void render_text_editor(TextEditor &window_obj);