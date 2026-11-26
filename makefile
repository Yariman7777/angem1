app: main.o grid.o graphics.o
	g++ main.o grid.o graphics.o -o app

main.o: main.cpp grid.h graphics.h point.h
	g++ -Wall -Wextra -c main.cpp

grid.o: grid.cpp grid.h point.h
	g++ -Wall -Wextra -c grid.cpp

graphics.o: graphics.cpp graphics.h grid.h point.h
	g++ -Wall -Wextra -c graphics.cpp

run: app
	./app

clean:
	rm -f *.o app output.ppm