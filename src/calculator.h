#pragma once

#include "raylib.h"
#include <string>

class Button{
    std::string label;
    Vector2 position;
    float radius=15;
    int font_size=18;
    Color color;
    Color highlight_color;
    Color text_color;
public:
    Button(std::string label, Vector2 position, float radius,
       Color color, int font_size, Color text_color,Color highlight_color){
        this->label=label;
        this->position=position;
        this->radius=radius;
        this->color=color;
        this->font_size=font_size;
        this->text_color=text_color;
        this->highlight_color=highlight_color;
       }
    void Draw(){
        Color current_color;
        if(IsClicked()){
            current_color=Fade(highlight_color,0.6f);
        }
        else if(IsHovered()){
        current_color=highlight_color;
        }
        else{
            current_color=color;
        }
        DrawCircle(position.x,position.y,radius,current_color);
        DrawText(label.c_str(),position.x-MeasureText(label.c_str(),font_size)/2,position.y-font_size/2,font_size,text_color);
    }
    bool IsHovered() {
    return CheckCollisionPointCircle(GetMousePosition(), position, radius);
    }
    bool IsClicked(){
        return IsHovered()&& IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }

};
void DrawEverything();