# Progetti di Algoritmi e Strutture Dati

## Ex 1 files:

- `qSortCD.c` -> logica del quick sort
- `qSortCD.h`
- `quickTest.c` -> unit tests
- `qMain.c` -> main del codice dove faccio il sort di `records.csv`
               Il quick sort era un po' più veloce del merge sort.
               Per fare il sort degli interi ha impiegato circa 18 secondi ed è stato un po' più lento per i float e ancora di più per le stringhe.

- `mergeSortTest.c` -> logica del merge sort
- `mergeSortTest.h`
- `mergeTest.c` -> unit tests
- `mMain.c` -> main del codice merge sort per il file `records.csv`
               Un po' più lento del quick sort.
               Per fare il sort degli interi ha impiegato circa 20 secondi ed è stato un po' più lento per i float e ancora di più per le stringhe.

## Ex 2 files:

- `editDistance.c` -> logica per trovare la distanza delle stringhe
- `editDistance.h`
- `distanceTest.c` -> unit tests
- `dMain.c` -> main del codice dove comparo le parole di `correctme.txt` con `dictionary.txt`
               Visto che `dictionary.txt` è ordinato, limito la ricerca della parola.
               Faccio anche due funzioni `if`:
               Una per fare la comparazione con parole del dizionario che sono solo con una lettera in più o in meno lunghe.
               L'altra per fare la comparazione con parole del dizionario che hanno almeno le prime o le ultime due lettere uguali.
               Impiega circa 2 secondi per l'esecuzione.

## Ex 3 files:

- `PriorityQueue.java`
- `PriorityQueueTest.java` -> Junit tests dell'esercizio

## Ex 4 files:

- `Edge.java`
- `Graph.java`
- `GraphFromCSV.java`
- `PrimAlgorithm.java`
- `GraphTest.java` -> Junit tests dell'esercizio
- `Main.java` -> dove faccio il main dell'esercizio 4 per `italian_dist_graph.csv`
                 Il peso complessivo alla fine risulta essere circa 89940 km 
                 o più precisamente 89939.91258557331 km.