Tüm: derleme calistir

derleme:
	gcc -I./include -I./include/planet -o ./lib/planet.o -c ./src/planet/planet.c
	gcc -I./include -I./include/planet -o ./lib/dwarfPlanet.o -c ./src/planet/dwarfPlanet.c
	gcc -I./include -I./include/planet -o ./lib/gasPlanet.o -c ./src/planet/gasPlanet.c
	gcc -I./include -I./include/planet -o ./lib/iceGiantPlanet.o -c ./src/planet/iceGiantPlanet.c
	gcc -I./include -I./include/planet -o ./lib/terrestrialPlanet.o -c ./src/planet/terrestrialPlanet.c
	gcc -I./include -o ./lib/human.o -c ./src/human.c
	gcc -I./include -o ./lib/spaceShip.o -c ./src/spaceShip.c
	gcc -I./include -o ./lib/fileReader.o -c ./src/filereader.c
	gcc -I./include -o ./lib/my_time.o -c ./src/my_time.c
	gcc -I./include -o ./lib/simulation.o -c ./src/simulation.c
	gcc -I./include -o ./lib/app.o -c ./src/app.c
	gcc -o ./bin/simulasyon \
		./lib/planet.o ./lib/dwarfPlanet.o ./lib/gasPlanet.o ./lib/iceGiantPlanet.o ./lib/terrestrialPlanet.o \
		./lib/human.o ./lib/spaceShip.o ./lib/fileReader.o ./lib/my_time.o ./lib/simulation.o ./lib/app.o

calistir:
	./bin/simulasyon