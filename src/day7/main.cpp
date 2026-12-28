#include "day7.hpp"
#include <bits/stdc++.h>

const std::string TARGET = "SHOVEL";
const std::string TARGET2 = "X";
int main()
{
    Day7::Parser p;
    std::string s;
     while (std::getline(std::cin, s))
        p.parse(s);
    std::cout << p.get_cord(TARGET).first << ", " << p.get_cord(TARGET).second << std::endl;
    std::cout << p.get_cord(TARGET2).first << ", " << p.get_cord(TARGET2).second << std::endl;
}