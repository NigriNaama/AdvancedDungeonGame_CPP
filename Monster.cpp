//
// Created by Naama Nigri on 20/01/2025.
//

#include "Monster.h"
#include "Sorcerer.h"
#include "Fighter.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


Monster& Monster::operator-=(Sorcerer& player) {

    int damage = player.get_damage_amount();

    if (player.is_shield_active()) {
        damage *= 2;
    }
    if (Current_life - damage < 0) {
        Current_life = 0;
    }
    else {
        Current_life -= damage;
    }

    return *this;
}

Monster& Monster::operator-=(Player& player) {

    int damage = player.attack();

    if (Current_life - damage < 0) {
        Current_life = 0;
    }
    else {
        Current_life -= damage;
    }

    return *this;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


int Dragon::calculateDamageTo(Player& player) const {

    return player.calculateDamageFrom(*this);

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int Goblin::calculateDamageTo(Player& player) const{

    return player.calculateDamageFrom(*this);
}







