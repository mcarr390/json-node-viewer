#pragma once

#include "resource.hpp"

class document_panel
{

public:
    document_panel();

    void DrawPanel(std::vector<resource>& resources);

    void StartModifying(size_t i, int x);

    void StopModifying();

    bool NewFunction(size_t i, int x);

    void DrawPropertyValue(const char *value);

    void DrawPropertyKey(const char *key);

    char editBuffer[64];  // dedicated buffer for rename

};