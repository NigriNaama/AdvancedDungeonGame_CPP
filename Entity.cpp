//
// Created by Naama Nigri on 19/01/2025.
//

#include "Entity.h"

Entity::Entity(const std::string& name, const int max_life, const int damage_amount) {

    Name = name;
    Max_life = max_life;
    Damage_amount = damage_amount;
    Current_life = max_life;

}
Entity::Entity(const Entity &other) {

    Name = other.Name;
    Max_life = other.Max_life;
    Damage_amount = other.Damage_amount;
    Current_life = other.Current_life;

}


std::string Entity::get_name() const {

    return Name;
}
int Entity::get_max_life() const {

    return Max_life;
}
int Entity::get_current_life() const {

    return Current_life;
}
int Entity::get_damage_amount() const {

    return Damage_amount;
}


Entity& Entity::operator+=(const int number){

    if (number < 0) { return(*this);}

    if (Current_life + number > Max_life) {
        Current_life = Max_life;
        return(*this);
    }

    Current_life += number;


    return *this;
}

Entity& Entity::operator-=(const int number) {

    if (Damage_amount - number < 0) {
        Damage_amount = 0;
    }
    else {
        Damage_amount  = Damage_amount - number;
    }

    return *this;
}

Entity& Entity::operator-=(const Entity& other) {

    if (Current_life - other.Damage_amount < 0) {
        Current_life = 0;
    }
    else {
        Current_life -= other.Damage_amount;
    }

    return *this;
}


bool Entity::operator==(const Entity& other) const{
    int entity1 = Current_life * Damage_amount;
    int entity2 = other.Current_life * other.Damage_amount;

    return entity1 == entity2;
}
bool Entity::operator>(const Entity& other) const{
    int entity1 = Current_life * Damage_amount;
    int entity2 = other.Current_life * other.Damage_amount;

    return entity1 > entity2;
}
bool Entity::operator<(const Entity& other) const{
    int entity1 = Current_life * Damage_amount;
    int entity2 = other.Current_life * other.Damage_amount;

    return entity1 < entity2;
}

std::ostream& operator<<(std::ostream& os, const Entity& other) {

    os << other.Name << " ("
    <<other.Current_life << "/"
    << other.Max_life << ") - "
    << other.Damage_amount;

    return os;

}


