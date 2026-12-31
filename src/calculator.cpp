#include "calculator.h"
#include <vector>
#include <cmath>
#include <sstream>

static std::string currentInput = "0";
static double savedValue = 0.0;
static ActionType lastOperation = ActionType::None;
static std::vector<Button> buttons = {
    // Row 1 - Scientific operations
    Button("sin",  {50, 150},  35, DARKBLUE, 20, WHITE, BLUE, ActionType::Sin),
    Button("cos",  {150, 150}, 35, DARKBLUE, 20, WHITE, BLUE, ActionType::Cos),
    Button("tan",  {250, 150}, 35, DARKBLUE, 20, WHITE, BLUE, ActionType::Tan),
    Button("sqrt", {350, 150}, 35, DARKBLUE, 20, WHITE, BLUE, ActionType::SquareRoot),

    // Row 2
    Button("x^2", {50, 230},  35, DARKBLUE, 20, WHITE, BLUE, ActionType::Square),
    Button("x^3", {150, 230}, 35, DARKBLUE, 20, WHITE, BLUE, ActionType::Cube),
    Button("C",   {250, 230}, 35, MAROON,   20, WHITE, RED, ActionType::Clear),
    Button("/",   {350, 230}, 35, DARKGRAY, 20, WHITE, ORANGE, ActionType::Divide),

    // Row 3
    Button("7", {50, 310},  35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("8", {150, 310}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("9", {250, 310}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("*", {350, 310}, 35, DARKGRAY, 20, WHITE, ORANGE, ActionType::Multiply),

    // Row 4
    Button("4", {50, 390},  35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("5", {150, 390}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("6", {250, 390}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("-", {350, 390}, 35, DARKGRAY, 20, WHITE, ORANGE, ActionType::Subtract),

    // Row 5
    Button("1", {50, 470},  35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("2", {150, 470}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("3", {250, 470}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button("+", {350, 470}, 35, DARKGRAY, 20, WHITE, ORANGE, ActionType::Add),

    // Row 6
    Button("+/-", {50, 550},  35, DARKGRAY, 20, WHITE, GRAY, ActionType::ToggleSign),
    Button("0",   {150, 550}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Digit),
    Button(".",   {250, 550}, 35, DARKGRAY, 20, WHITE, GRAY, ActionType::Decimal),
    Button("=",   {350, 550}, 35, ORANGE,   20, BLACK, GOLD, ActionType::Equals)
};

void DrawDisplay(){
    int fontSize = 40;
    int textWidth = MeasureText(currentInput.c_str(), fontSize);

    DrawText(currentInput.c_str(),
             380 - textWidth,
             40,
             fontSize,
             WHITE);
}

void DrawEverything(){
    DrawDisplay();
    for(Button& button : buttons){
        button.Draw();
    }
}
void UpdateEverything(){
    for(Button& button : buttons){
        button.Update();
    }
}
void AddDigit(const std::string & label){
    if(currentInput=="0"){
        currentInput=label;
    }
    else{currentInput+=label;}

}
void AddDecimal(){
    if(currentInput.find('.')== std::string::npos){
        currentInput=currentInput+'.';
    }
    
}
void Clear(){
    currentInput="0";
}
void ToggleSign(){
    if(currentInput=="0"){
        return;
    }
    if(currentInput[0]!='-'){
        currentInput.insert(0,"-");
    }else{
        currentInput.erase(0,1);
    }
}
void Operation(ActionType newoperation){
    double number=std::stod(currentInput);
    switch (lastOperation) {
        case ActionType::None:
            savedValue = number;
            break;

        case ActionType::Add:
            savedValue += number;
            break;

        case ActionType::Subtract:
            savedValue -= number;
            break;

        case ActionType::Multiply:
            savedValue *= number;
            break;

        case ActionType::Divide:
            if(number!=0){
            savedValue /= number;
            }
            break;

        default:
            break;
    }

    lastOperation = newoperation;
    currentInput = "0";
}
void Sin(){
    double number=std::stod(currentInput);
    number=std::sin(number);
    std::ostringstream stream;
    stream<<number;
    currentInput=stream.str();
}
void Cos(){
    double number=std::stod(currentInput);
    number=std::cos(number);
    std::ostringstream stream;
    stream<<number;
    currentInput=stream.str();
}
void Tan(){
    double number=std::stod(currentInput);
    number=std::tan(number);
    std::ostringstream stream;
    stream<<number;
    currentInput=stream.str();
}
void Sqrt(){
    double number=std::stod(currentInput);
    number=std::sqrt(number);
    std::ostringstream stream;
    stream<<number;
    currentInput=stream.str();
}
void Square(){
    double number=std::stod(currentInput);
    number=number*number;
    std::ostringstream stream;
    stream<<number;
    currentInput=stream.str();
}
void Cube(){
    double number=std::stod(currentInput);
    number=number*number*number;
    std::ostringstream stream;
    stream<<number;
    currentInput=stream.str();
}
void Equals(){
    Operation(ActionType::None);
    std::ostringstream stream;
    stream<<savedValue;
    currentInput=stream.str();
}