
Dungeon: main.o Entity.o Fighter.o Monster.o Room.o Game.o Sorcerer.o
	g++ main.o Entity.o Fighter.o Monster.o Room.o Game.o Sorcerer.o -o Dungeon

Entity.o: Entity.cpp Entity.h
	g++ -c Entity.cpp

Fighter.o: Fighter.cpp Fighter.h Player.h Entity.h Monster.h
	g++ -c Fighter.cpp

Game.o: Game.cpp Game.h Room.h Monster.h Entity.h Player.h
	g++ -c Game.cpp

Monster.o: Monster.cpp Monster.h Entity.h Player.h Sorcerer.h Fighter.h
	g++ -c Monster.cpp

Room.o: Room.cpp Room.h Monster.h Entity.h Player.h
	g++ -c Room.cpp

Sorcerer.o: Sorcerer.cpp Sorcerer.h Player.h Entity.h Monster.h
	g++ -c Sorcerer.cpp

main.o: main.cpp Game.h Room.h Monster.h Entity.h Player.h Fighter.h Sorcerer.h
	g++ -c main.cpp

clean:
	rm -f *.o Dungeon


zip:
