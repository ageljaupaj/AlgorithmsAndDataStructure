# Makefile per compilare il progetto Java e C

# Comando di compilazione per Java
JAVAC = javac
JFLAGS = -cp .:./lib/*  # Assicurati di includere tutti i file .jar necessari
JAVA_SRC = Main.java Edge.java Graph.java GraphFromCSV.java GraphTest.java PrimAlgorithm.java
JAVA_CLASSES = Main.class Edge.class Graph.class GraphFromCSV.class GraphTest.class PrimAlgorithm.class

# Comando di compilazione per C
CC = gcc
CFLAGS = -Wall -I./test
C_SRC = Ex1/quickTest.c Ex1/qSortCD.c test/unity.c Ex1/mergeTest.c Ex1/mergeSort.c Ex2/distanceTest.c Ex2/editDistance.c Ex1/qMain.c Ex1/mergeSort.c Ex2/dMain.c Ex2/editDistance.c
C_OBJ = $(C_SRC:.c=.o)
EXE = Ex1/test_qex1 Ex1/main_qex1 Ex2/test_ex2 Ex2/main_ex2

# Target di default
all: $(JAVA_CLASSES) $(EXE)

# Compilazione Java
%.class: %.java
	$(JAVAC) $(JFLAGS) $<

# Compilazione C
Ex1/test_qex1: Ex1/quickTest.o Ex1/qSortCD.o test/unity.o
	$(CC) $(CFLAGS) $^ -o $@
Ex1/main_qex1: Ex1/qMain.o Ex1/qSortCD.o
	$(CC) $(CFLAGS) $^ -o $@
Ex1/test_mex1: Ex1/mergeTest.o Ex1/mergeSort.o test/unity.o
	$(CC) $(CFLAGS) $^ -o $@
Ex2/test_ex2: Ex2/distanceTest.o Ex2/editDistance.o test/unity.o
	$(CC) $(CFLAGS) $^ -o $@
Ex2/main_ex2: Ex2/dMain.o Ex2/editDistance.o
	$(CC) $(CFLAGS) $^ -o $@

# Regole per la compilazione degli oggetti C
Ex1/quickTest.o: Ex1/quickTest.c test/unity.c Ex1/qSortCD.c
	$(CC) $(CFLAGS) -c $< -o $@
Ex1/qMain.o: Ex1/qMain.c Ex1/qSortCD.c
	$(CC) $(CFLAGS) -c $< -o $@
Ex1/mergeTest.o: Ex1/mergeTest.c test/unity.c Ex1/mergeSort.c
	$(CC) $(CFLAGS) -c $< -o $@
Ex2/distanceTest.o: Ex2/distanceTest.c test/unity.c Ex2/editDistance.c
	$(CC) $(CFLAGS) -c $< -o $@
Ex2/dMain.o: Ex2/dMain.c Ex2/editDistance.c
	$(CC) $(CFLAGS) -c $< -o $@

# Pulizia dei file compilati
clean:
	rm -f *.class $(C_OBJ) $(EXE)

# Targets per eseguire i test C
quickTest: Ex1/test_qex1
	./Ex1/test_qex1

quickRun: Ex1/main_qex1
	./Ex1/main_qex1

mergeTest: Ex1/test_mex1
	./Ex1/test_mex1

mergeRun: Ex1/main_mex1
	./Ex1/main_mex1

distanceTest: Ex2/test_ex2
	./Ex2/test_ex2

distanceRun: Ex2/main_ex2
	./Ex2/main_ex2

.PHONY: all clean quickTest quickRun mergeTest mergeRun distanceTest distanceRun