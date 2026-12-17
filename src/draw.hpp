#pragma once
#include <cstdint>

// Абстрактный вывод: scenes не знают про SDL или GL. Backend реализует эти методы.
struct Draw {
    virtual ~Draw() = default;
    virtual void Rect(int x, int y, int w, int h, uint32_t rgba) = 0;
    virtual void Text(int x, int y, const char* utf8, uint32_t rgba, int scale = 1) = 0;
    virtual void Image(const char* name, int x, int y) = 0;
    virtual void Fade(float alpha) = 0;
    virtual void Sound(const char* name) = 0;
};
