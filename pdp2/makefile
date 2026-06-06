hepsi: derle calistir

derle:
	gcc -I ./include/ -o ./lib/DosyaIslemleri.o -c ./src/DosyaIslemleri.c
	gcc -I ./include/ -o ./lib/Yerlesim.o -c ./src/Yerlesim.c
	gcc -I ./include/ -o ./lib/Kisi.o -c ./src/Kisi.c
	gcc -I ./include/ -o ./lib/Mahalle.o -c ./src/Mahalle.c
	gcc -I ./include/ -o ./lib/Ilce.o -c ./src/Ilce.c
	gcc -I ./include/ -o ./lib/Sehir.o -c ./src/Sehir.c
	gcc -I ./include/ -o ./lib/Menu.o -c ./src/Menu.c
	gcc -I ./include/ -o ./lib/Oyun.o -c ./src/Oyun.c
	gcc -I ./include/ -o ./lib/Hesaplamalar.o -c ./src/Hesaplamalar.c
	gcc -I ./include/ -o ./bin/program.exe ./lib/DosyaIslemleri.o ./lib/Yerlesim.o ./lib/Kisi.o ./lib/Mahalle.o ./lib/Ilce.o ./lib/Sehir.o ./lib/Menu.o ./lib/Oyun.o ./lib/Hesaplamalar.o ./src/main.c

calistir: 
	./bin/program.exe