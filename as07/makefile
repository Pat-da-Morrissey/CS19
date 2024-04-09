CPP = g++

cs19_coreutils: cs19_tac cs19_uniq cs19_tr


cs19_tac: cs19_tac.o
	$(CPP) -o cs19_tac cs19_tac.o

cs19_uniq: cs19_uniq.o
	$(CPP) -o cs19_uniq cs19_uniq.o

cs19_tr: cs19_tr.o
	$(CPP) -o cs19_tr cs19_tr.o

cs19_tac.o: cs19_tac.cpp
	$(CPP) -c cs19_tac.cpp

cs19_uniq.o: cs19_uniq.cpp
	$(CPP) -c cs19_uniq.cpp

cs19_tr.o: cs19_tr.cpp
	$(CPP) -c cs19_tr.cpp

clean:
	rm -f cs19_tac.o cs19_uniq.o cs19_tr.o