#include "mocha.h"
#include "ingredient.h"
#include "sub_ingredients.h"

double Mocha::price() {
    double price = 0.0;
    for (const auto& i : ingredients) {
        price += i->price();
    }
    for (const auto& i : side_items) {
        price += i->price();
    }
    return price;
}

std::string Mocha::get_name() const {
    return name;
}

Mocha::Mocha()
{
    name = "Mocha";
    ingredients.push_back(new Espresso(2));
    ingredients.push_back(new Milk(2));
    ingredients.push_back(new MilkFoam(1));
    ingredients.push_back(new Chocolate(1));
}

Mocha::Mocha(const Mocha& mocha) : EspressoBased(mocha) {
    name = mocha.get_name();
    for (const auto& i : mocha.side_items) {
        side_items.push_back(i->clone());
    }
}

Mocha& Mocha::operator=(const Mocha& mocha) {
    if (this == &mocha) {
        return *this;
    }
    EspressoBased::operator=(mocha);
    side_items.clear();
    for (const auto& i : mocha.side_items) {
        side_items.push_back(i->clone());
    }
    return *this; 
}

void Mocha::add_side_item(Ingredient* side) {
    side_items.push_back(side);
}

std::vector<Ingredient*>& Mocha::get_side_items() {
    return side_items;
}

Mocha::~Mocha()
{
    for(const auto& i : side_items)
        delete i;
    side_items.clear();
}