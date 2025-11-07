#ifndef ESPRESSO_BASED_H
#define ESPRESSO_BASED_H

#include <string>
#include <vector>
#include "ingredient.h"

class EspressoBased
{
public:
    virtual std::string get_name() const;
    virtual double price() = 0;

    void brew();
    std::vector<Ingredient*>& get_ingredients();

    virtual ~EspressoBased();

protected:
    EspressoBased(){};
    EspressoBased(const EspressoBased& esp) {
        for (const auto& i : esp.ingredients) {
            ingredients.push_back(i->clone());
        }
        name = esp.name;
    }
    EspressoBased& operator=(const EspressoBased& esp) {
        if (&esp == this) {
            return *this;
        }
        ingredients.clear();
        for (const auto& i : esp.ingredients) {
            ingredients.push_back(i->clone());
        }
        name = esp.name;
        return *this;
    }

    std::vector<Ingredient*> ingredients;
    std::string name;

};

#endif // ESPRESSO_BASED_H