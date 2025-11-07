#include "cappuccino.h"
#include "ingredient.h"
#include "sub_ingredients.h"

double Cappuccino::price() {
    double price = 0.0;
    for (const auto& i : ingredients) {
        price += i->price();
    }
    for (const auto& i : side_items) {
        price += i->price();
    }
    return price;
}

std::string Cappuccino::get_name() const {
    return name;
}

Cappuccino::Cappuccino()
{
    name = "Cappuccino";
    ingredients.push_back(new Espresso(2));
    ingredients.push_back(new Milk(2));
    ingredients.push_back(new MilkFoam(1));
}

Cappuccino::Cappuccino(const Cappuccino& cap) : EspressoBased(cap) {
    name = cap.get_name();
    for (const auto& i : cap.side_items) {
        side_items.push_back(i->clone());
    }
}

Cappuccino& Cappuccino::operator=(const Cappuccino& cap) {
    if (this == &cap) {
        return *this;
    }
    EspressoBased::operator=(cap);
    side_items.clear();
    for (const auto& i : cap.side_items) {
        side_items.push_back(i->clone());
    }
    return *this; 
}

void Cappuccino::add_side_item(Ingredient* side) {
    side_items.push_back(side);
}

std::vector<Ingredient*>& Cappuccino::get_side_items() {
    return side_items;
}

Cappuccino::~Cappuccino()
{
    for(const auto& i : side_items)
        delete i;
    side_items.clear();
}