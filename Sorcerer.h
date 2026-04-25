//
// Created by Naama Nigri on 20/01/2025.
//

#ifndef SORCERER_H
#define SORCERER_H
#include "Player.h"


class Sorcerer : public Player{

    public:
    // constructor initializes the sorcerer name, max life, and damage. special ability starts as active.
    Sorcerer(const std::string& name, const int max_life, const int damage_amount): Player(name, max_life, damage_amount) {};

    //reduces the sorcerer life based on the monster damage.
    Sorcerer& operator-=(Monster& other);

    int get_damage_amount() const;

    static std::string get_type() {return "sorcerer";}
    //updates the sorcerer counter, and control the special ability
    void operator++() ;

    int attack();
    //calculates how much damage the sorcerer deals.
    int calculateDamageFrom(const Dragon& dragon) const;
    int calculateDamageFrom(const Goblin& goblin) const;
};



#endif //SORCERER_H
