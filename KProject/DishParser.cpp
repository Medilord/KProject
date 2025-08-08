#include "DishParser.h"




Dish* DishParser::parse(const std::string& line) {
    
    std::smatch match;
    if (!std::regex_match(line, match, LineRegExp)) {
        return nullptr; 
    }

    std::string DishName = match[1].str();
    std::string Category = match[3].str();
    uint32_t Price = (uint32_t)std::stoul(match[5].str()); // ћб сделать try-catch дл€ проверки переполнени€ uint32_t

    return new Dish(DishName, Category, Price);


}


/*
bool DishParser::isValid(const std::string& line) {
    
    return std::regex_match(line, LineRegExp);

}
*/