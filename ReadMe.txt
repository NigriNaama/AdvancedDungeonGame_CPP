
Dungeon Game Main Program

The program ment to simulate a dungeon exploration game where the player
navigates through rooms, fights monsters, and uses campfires to heal.
The program manages the dungeon, player stats, and interactions with the game environment.

Room Management
function
    room creation
        creates room based on the configuration file
    room connection
        link rooms base of their name and creates a path to navigate in the game
    room details
        - healing points from the fire
        - ptr to monster
        - connected rooms

Player and Monster Management

    Player Initialization:
        Players can choose between a Fighter or Sorcerer, each with unique abilities.
        Player stats are initialized based on input arguments.

    Monster Interaction:
        Monsters are initialized based on the configuration file.
        Each monster type Dragon, Goblin that interacts differently with the player

    fight
    	simulates a fight between the player and monsters in a turn-based manner.


Fighter
	Special Ability
	Fighter can block every incoming attack once every 4 turns.
	when the ability is active, the player does not lose health from the attack.

Sorcerer
	Special Ability:
	the Sorcerer deals double damage to monsters once every 4 turns.
	the double damage is applied in addition to their base damage.

Dragon
	Special Attribute:
	deals double damage to Sorcerers.
	deals half damage to Fighters.

Goblin
	special Attribute:
	deals half damage to Sorcerers.
	deals double damage to Fighters.



Game Functions

game setup
	rooms and their connections are created based on a configuration file
	Each room has (unique id, healing points (if there is a fire), monster attributes (type health and damage), links to other rooms

game
	reads a configuration file and sets up the dungeon environment
	run the game:
	handles players, room navigation, fights
	determines the outcomes of fights between the player and monsters


configuration file
<room_id> <fire_points> <monster_type> <monster_health> <monster_damage>

examples
0 10 N
1 0 D 35 10
2 0 D 80 1
3 0 G 1 1



run the program
./Dungeon <player_type> <player_health> <player_damage> <path_to_config_file>

./Dungeon F 100 20 config_file.txt
or
./Dungeon S 100 20 config_file.txt < input_file.txt



Project files
	Headers and Sources:
	Room.h and Room.cpp
	    handle room creation properties and connections.
	Entity.h and Entity.cpp
	    manage the Player and Monsters classes.
	Player.h
    	class defining the player character.
    	Includes shared functionality for all player types, such as health management and attacks.
    Fighter.h and Fighter.cpp
        Implement the Fighter player type, with its special ability to block the attack every 4 plays
    Sorcerer.h and Sorcerer.cpp
        Implement the Sorcerer player type, with its special ability to deal double damage in the attack every 4 plays
    Monster.h and Monster.cpp
    	class defining the monsters (dragon, goblin) in the game and their behavior.
	Game.h and Game.cpp
	    manage all the game
	main.cpp: start point to the program


