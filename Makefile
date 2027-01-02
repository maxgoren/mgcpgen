mgcpgen:
	g++ -c src/cfg/calc_nullable.cpp
	g++ -c src/cfg/calc_firsts.cpp
	g++ -c src/cfg/calc_follows.cpp
	g++ -c src/cfg/cfg.cpp
	g++ -c src/cfg/production.cpp
	g++ -c src/ll_gen/ll_gen.cpp
	g++ -c src/lr_gen/lr_item.cpp
	g++ -c src/lr_gen/lr_state.cpp
	g++ -c src/lr_gen/lr_gen.cpp
	g++ -c src/serialize.cpp
	g++ -c src/mgcpgen.cpp 
	g++ *.o -o mgcpgen -lmgclex

install:
	cp mgcpgen /usr/local/bin

clean:
	rm *.o
	rm mgcpgen
