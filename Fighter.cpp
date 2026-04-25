//
// Created by Naama Nigri on 19/01/2025.
//

#include "Fighter.h"
#include "Monster.h"

Fighter& Fighter::operator-=(Monster& monster) {

    int damage = monster.calculateDamageTo(*this);

    if (shield) {
        damage = 0;
        use_shield();
    }

    if (Current_life - damage < 0) {
        Current_life = 0;
    }
    else {
        Current_life -= damage;
    }

    return *this;
}


void Fighter::operator++() {
    counter++;
    if (counter == 4) {
        shield = true;
        counter = 0;
    }
}




int Fighter::calculateDamageFrom(const Dragon& dragon) const {
    if (this->is_shield_active()) {
        return  0;
    }
    return static_cast<int>(dragon.get_damage_amount() / 2);
}
int Fighter::calculateDamageFrom(const Goblin& goblin) const {
    if (this->is_shield_active()) {
        return  0;
    }
    return goblin.get_damage_amount() * 2;
}


int Fighter::attack() {

    return this->get_damage_amount();
}