//
// Created by Naama Nigri on 20/01/2025.
//

#include "Sorcerer.h"

#include "Monster.h"

Sorcerer& Sorcerer::operator-=(Monster& other) {
    const int damage = other.calculateDamageTo(*this);

    if (Current_life - damage < 0) {
        Current_life = 0;
    }
    else {
        Current_life -= damage;
    }

    return *this;
}
void Sorcerer::operator++(){
    if (counter == 4) {
        shield = true;
        counter = 0;
    }
    counter++;
}


int Sorcerer::get_damage_amount() const {

    if (shield) {
        return Damage_amount * 2;
    }
    return Damage_amount;
}


int Sorcerer::calculateDamageFrom(const Dragon& dragon) const {

    return dragon.get_damage_amount() * 2;

}
int Sorcerer::calculateDamageFrom(const Goblin& goblin) const {
    return static_cast<int>(goblin.get_damage_amount() / 2);
}

int Sorcerer::attack() {

    int damage = this->get_damage_amount();

    if (this->shield) {
        this->use_shield();
    }

    return damage;


}