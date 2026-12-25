#pragma once

#include "raylib.h"
#include <string>

class Button{
    std::string label;
    Vector2 position;
    float radius=15;
    int font_size=18;
    Color color;
    Color text_color;
public:
    Button(std::string label, Vector2 position, float radius,
       Color color, int font_size, Color text_color){
        this->label=label;
        this->position=position;
        this->radius=radius;
        this->color=color;
        this->font_size=font_size;
        this->text_color=text_color;
       }
    void Draw(){
        DrawCircle(position.x,position.y,radius,color);
        DrawText(label.c_str(),position.x-MeasureText(label.c_str(),font_size)/2,position.y-font_size/2,font_size,text_color);
    }

};
void DrawEverything();