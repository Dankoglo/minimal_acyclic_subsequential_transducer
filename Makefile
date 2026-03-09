
build:
#	g++ -c tr*.cpp -g
#	g++ -fsanitize=address *.o -o tr_build
	g++ -c tr*.cpp
	g++ *.o -o tr_build
	rm *.o