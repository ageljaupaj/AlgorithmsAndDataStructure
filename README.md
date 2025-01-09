# Progetti di Algoritmi e Strutture Dati

## Ex 1 files:

- 'qSortCD.c' -> logica del quick sort. È un algoritmo di ordinamento che funziona scegliendo un "pivot" e dividendo ricorsivamente gli elementi più piccoli e più grandi rispetto al pivot. La sua complessità media è O(n log n), ma nel caso peggiore può arrivare a O(n²) se il pivot non è scelto bene. Comunque, di solito è più veloce di altri algoritmi come il merge sort per set di dati casuali.

- 'qSortCD.h' -> Header file che dichiara le funzioni utilizzate nel file qSortCD.c.

'quickTest.c' -> Unità di test per il quicksort. Qui si testano vari casi per assicurarsi che l'algoritmo funzioni correttamente.

- 'qMain.c' -> Main del codice dove faccio il sort del file records.csv. Ho testato sia il quicksort che il merge sort, e il quicksort è risultato più veloce. Per ordinare interi ha impiegato circa 18 secondi, mentre per i float e le stringhe è stato un po' più lento, ma comunque più veloce del merge sort.

- 'mergeSort.c' -> logica del merge sort. È un algoritmo di ordinamento che utilizza la tecnica "divide et impera". La sua complessità è sempre O(n log n), ed è stabile, il che significa che mantiene l'ordine degli elementi uguali. Però è di solito più lento rispetto al quicksort in pratica.

- 'mergeSort.h' -> Header file per il merge sort.

- 'mergeTest.c' -> Unità di test per il merge sort.

- 'mMain.c' -> Main del codice per il merge sort, dove ordino il file records.csv. Risulta essere un po' più lento del quicksort: per ordinare gli interi ha impiegato circa 20 secondi, e ancora di più per i float e le stringhe.

## Ex 2 files:

- 'editDistance.c' -> logica per calcolare la distanza di edit tra due stringhe. Questo algoritmo misura la differenza tra due stringhe, ovvero quante operazioni (inserimento, cancellazione o sostituzione) sono necessarie per trasformare una stringa nell'altra.

- 'editDistance.h' -> Header file per la funzione di distanza di edit.

- 'distanceTest.c' -> Unità di test per la funzione di distanza di edit.

- 'dMain.c' -> Main dove confronto le parole di correctme.txt con dictionary.txt. Il file dictionary.txt è già ordinato, quindi limito la ricerca della parola per velocizzare il processo. Ho anche aggiunto due funzioni "if" per confrontare parole con una lettera in più o in meno, o che hanno almeno due lettere iniziali o finali uguali. L'esecuzione impiega circa 2 secondi.

## Ex 3 files:

- 'PriorityQueue.java' -> Qui c'è l'implementazione di una coda di priorità. La coda di priorità è una struttura dati in cui ogni elemento ha una "priorità" associata. Gli elementi vengono estratti in ordine di priorità (dal più basso al più alto, o viceversa). La coda di priorità viene implementata utilizzando un heap binario, il che rende le operazioni di inserimento e rimozione del minimo molto veloci (O(log n)).

- 'PriorityQueueTest.java' -> Test JUnit per la coda di priorità. Qui vengono testate le operazioni come inserimento, estrazione del minimo e rimozione di un elemento.

## Ex 4 files:

- 'Edge.java' -> Definisce un oggetto "Edge", che rappresenta un arco in un grafo, con un nodo di partenza, uno di destinazione e un peso.

- 'Graph.java' -> Qui c'è l'implementazione del grafo, con la logica per aggiungere nodi e archi, e altre funzioni per manipolare e interrogare il grafo.

- 'GraphFromCSV.java' -> Questo file contiene il codice per costruire un grafo a partire da un file CSV, che contiene informazioni sui nodi e gli archi.

- 'PrimAlgorithm.java' -> L'algoritmo di Prim, che trova l'albero di copertura minimo di un grafo. Funziona selezionando il nodo con il peso minimo e poi esplorando i nodi adiacenti, finché tutti i nodi non sono visitati. La sua complessità è O(E log V), dove E è il numero di archi e V il numero di nodi.

- 'GraphTest.java' -> Test JUnit per il grafo e l'algoritmo di Prim. Si testano operazioni come l'aggiunta di nodi e archi e l'esecuzione dell'algoritmo di Prim.

- 'Main.java' -> Main dove eseguo l'algoritmo di Prim su italian_dist_graph.csv. Alla fine, il peso totale dell'albero di copertura minimo risulta essere circa 89940 km (esattamente 89939.91258557331 km).