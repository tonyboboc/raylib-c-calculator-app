#include "calculator.h"
#include <vector>

std::vector<Button> buttons = {
    Button("7", {100, 100}, 15, DARKGRAY, 18, WHITE,ORANGE)
};

void DrawEverything(){
    for(Button& button : buttons){
        button.Draw();
    }
}