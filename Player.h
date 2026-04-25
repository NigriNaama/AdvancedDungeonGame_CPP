//
// Created by Naama Nigri on 19/01/2025.
//

#ifndef PLAYER_H
#define PLAYER_H
#include "Entity.h"



//forward declaration to monster to avoid circular includes
class Monster;
class Dragon;
class Goblin;

class Player : public Entity {// Player class inherits from Entity.represents a player in the game

    protected:
        bool shield;// if the special ability is activated
        int counter; // count 4 turns to activate the special ability

    public:
        // constructor initializes the player name, max life, and damage. special ability starts as active.
        Player(const std::string& name, const int max_life, const int damage_amount): Entity(name, max_life, damage_amount), shield(true), counter(0) {};

        // pure virtual function to add and control the special ability. implemented by derived classes.
        virtual void operator++() = 0;

        // pure virtual function to reduce player life by monster attack. implemented by derived classes.
        virtual Player& operator-=(Monster& other) = 0;

        static std::string get_type() {return "player";}

        // returns true if the shield is active.
        bool is_shield_active() const {return shield;};

        virtual int attack() = 0;
        // disables the shield and resets the counter.
        void use_shield() {shield = false; counter = 0;};

        // pure virtual function to calculate how much damage the player deals. implemented by derived classes.
        virtual int calculateDamageFrom(const Dragon& dragon) const = 0;
        virtual int calculateDamageFrom(const Goblin& dragon) const = 0;


};



#endif //PLAYER_H
