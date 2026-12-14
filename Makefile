all: obj/ build/ obj/wall.c.o obj/sector.c.o obj/main.c.o build/doom 
OSMODE := l

obj/: 
ifeq (${OSMODE}, l)
	mkdir -p obj
else
	mkdir obj
endif

build/: 
ifeq (${OSMODE}, l)
	mkdir -p build
else
	mkdir build
endif

obj/wall.c.o: src/wall.c 
ifeq (${OSMODE}, l)
	${CC} src/wall.c -c -o obj/wall.c.o -Iinclude -O3
else
	${CC} src/wall.c -c -o obj/wall.c.o -Iinclude -O3
endif


obj/sector.c.o: src/sector.c 
ifeq (${OSMODE}, l)
	${CC} src/sector.c -c -o obj/sector.c.o -Iinclude -O3
else
	${CC} src/sector.c -c -o obj/sector.c.o -Iinclude -O3
endif


obj/main.c.o: src/main.c 
ifeq (${OSMODE}, l)
	${CC} src/main.c -c -o obj/main.c.o -Iinclude -O3
else
	${CC} src/main.c -c -o obj/main.c.o -Iinclude -O3
endif


build/doom: obj/wall.c.o obj/sector.c.o obj/main.c.o 
ifeq (${OSMODE}, l)
	${CC} obj/wall.c.o obj/sector.c.o obj/main.c.o -o build/doom -lSDL3 -lm
else
	${CC} obj/wall.c.o obj/sector.c.o obj/main.c.o -o build/doom -lSDL3 -lm
endif


clean:
	rm -r obj
	rm -r build
.PHONY: clean


gencommands:
	mkdir emmgtemp
ifeq (${OSMODE}, l)
	clang src/wall.c  -Iinclude -O3 -MJ emmgtemp/0.json -fsyntax-only
else
	clang src/wall.c  -Iinclude -O3 -MJ emmgtemp/0.json -fsyntax-only
endif
ifeq (${OSMODE}, l)
	clang src/sector.c  -Iinclude -O3 -MJ emmgtemp/1.json -fsyntax-only
else
	clang src/sector.c  -Iinclude -O3 -MJ emmgtemp/1.json -fsyntax-only
endif
ifeq (${OSMODE}, l)
	clang src/main.c  -Iinclude -O3 -MJ emmgtemp/2.json -fsyntax-only
else
	clang src/main.c  -Iinclude -O3 -MJ emmgtemp/2.json -fsyntax-only
endif
# not cross platform here sad i think
	echo [ > emmgtemp/[
	echo ] > emmgtemp/]
	cat emmgtemp/[ emmgtemp/*.json emmgtemp/] > compile_commands.json
	rm -r emmgtemp
