#ifndef SUB_INGREDIENTS_H
#define SUB_INGREDIENTS_H

class Cinnamon : public Ingredient
{
public:
    Cinnamon(size_t units) : Ingredient{5, units}
    {
        this->name = "Cinnamon";
    }

    virtual std::string get_name() {return this->name;}

    Cinnamon* clone() const {return new Cinnamon(*this);}
};

class Chocolate : public Ingredient
{
public:
    Chocolate(size_t units) : Ingredient{5, units}
    {
        this->name = "Chocolate";
    }

    virtual std::string get_name() {return this->name;}

    Chocolate* clone() const {return new Chocolate(*this);}
};

class Sugar : public Ingredient
{
public:
    Sugar(size_t units) : Ingredient{1, units}
    {
        this->name = "Sugar";
    }

    virtual std::string get_name() {return this->name;}

    Sugar* clone() const {return new Sugar(*this);}
};

class Cookie : public Ingredient
{
public:
    Cookie(size_t units) : Ingredient{10, units}
    {
        this->name = "Cookie";
    }

    virtual std::string get_name() {return this->name;}

    Cookie* clone() const {return new Cookie(*this);}
};

class Espresso : public Ingredient
{
public:
    Espresso(size_t units) : Ingredient{15, units}
    {
        this->name = "Espresso";
    }

    virtual std::string get_name() {return this->name;}

    Espresso* clone() const {return new Espresso(*this);}
};

class Milk : public Ingredient
{
public:
    Milk(size_t units) : Ingredient{10, units}
    {
        this->name = "Milk";
    }

    virtual std::string get_name() {return this->name;}

    Milk* clone() const {return new Milk(*this);}
};

class MilkFoam : public Ingredient
{
public:
    MilkFoam(size_t units) : Ingredient{5, units}
    {
        this->name = "MilkFoam";
    }

    virtual std::string get_name() {return this->name;}

    MilkFoam* clone() const {return new MilkFoam(*this);}
};

class Water : public Ingredient
{
public:
    Water(size_t units) : Ingredient{1, units}
    {
        this->name = "Water";
    }

    virtual std::string get_name() {return this->name;}

    Water* clone() const {return new Water(*this);}
};


#endif // SUB_INGREDIENTS_H