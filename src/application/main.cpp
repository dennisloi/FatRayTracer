#include <SFML/Graphics.hpp>
#include <filesystem>
#include <vector>

#include "core/Color.h"
#include "core/Triangle.h"
#include "core/Vector.h"
#include <iostream>

#include <future>

#include <fstream>

#include "scene_suzanne.h"

#define window_width 600
#define window_height 600
#define font_path "../../src/assets/fonts/Open_Sans/OpenSans-VariableFont_wdth,wght.ttf"


int main()
{
    std::cout << std::filesystem::current_path() << std::endl;
    std::cout << std::filesystem::exists(font_path) << std::endl;
    draw_suzanne();
}
