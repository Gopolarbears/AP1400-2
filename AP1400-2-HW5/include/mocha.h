#ifndef MOCHA_H
#define MOCHA_H

#include "espresso_based.h"
#include "ingredient.h"

class Mocha : public EspressoBased
{
public:
    Mocha();
    Mocha(const Mocha& mocha);
	~Mocha();
    Mocha& operator=(const Mocha& mocha);

    virtual std::string get_name() const;
    virtual double price();

    void add_side_item(Ingredient* side);
    std::vector<Ingredient*>& get_side_items();

private:
    std::vector<Ingredient*> side_items;

};

#endif // MOCHA_H