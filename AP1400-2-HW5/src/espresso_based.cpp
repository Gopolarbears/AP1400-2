#include "espresso_based.h"
#include "ingredient.h"

std::string EspressoBased::get_name() const {
    return name;
}

void EspressoBased::brew() {
}

std::vector<Ingredient*>& EspressoBased::get_ingredients() {
    return ingredients;
}

EspressoBased::~EspressoBased()
{
    for(const auto& i : ingredients)
        delete i;
    ingredients.clear();
}