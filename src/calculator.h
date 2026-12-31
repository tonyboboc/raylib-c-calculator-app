#pragma once

#include "raylib.h"
#include <string>
enum class ActionType{
    Digit,
    Decimal,
    Add,
    Subtract,
    Multiply,
    Divide,
    Sin,
    Cos,
    Tan,
    SquareRoot,
    Square,
    Cube,
    ToggleSign,
    Clear,
    Equals,
    None
};
void Equals();
void Operation(ActionType newoperation);
void AddDigit(const std::string & label);
void AddDecimal();
void Clear();
void ToggleSign();
void Sin();
void Cos();
void Tan();
void Sqrt();
void Cube();
void Square();
class Button{
    std::string label;
    Vector2 position;
    float radius=15;
    int font_size=18;
    Color color;
    Color highlight_color;
    Color text_color;
    ActionType action;
public:
    Button(std::string label, Vector2 position, float radius,
       Color color, int font_size, Color text_color,Color highlight_color,ActionType action){
        this->label=label;
        this->position=position;
        this->radius=radius;
        this->color=color;
        this->font_size=font_size;
        this->text_color=text_color;
        this->highlight_color=highlight_color;
        this->action=action;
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
    void Update(){
        if (!IsClicked()) {
            return;
        }

        switch (action) {
            case ActionType::Digit:
                AddDigit(label);
                break;

            case ActionType::Decimal:
                AddDecimal();
                break;

            case ActionType::Clear:
                Clear();
                break;

            case ActionType::ToggleSign:
                ToggleSign();
                break;
            case ActionType::Add:
            case ActionType::Subtract:
            case ActionType::Multiply:
            case ActionType::Divide:
                Operation(action);
                break;
            case ActionType::Equals:
                Equals();
                break;
            case ActionType::Sin:
                Sin();
                break;
            case ActionType::Cos:
                Cos();
                break;
            case ActionType::Tan:
                Tan();
                break;
            case ActionType::SquareRoot:
                Sqrt();
                break;
            case ActionType::Cube:
                Cube();
                break;
            case ActionType::Square:
                Square();
                break;
            default:
                break;
        }
    }
};
void DrawEverything();
void UpdateEverything();