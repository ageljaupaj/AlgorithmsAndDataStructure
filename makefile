quickTest:
	gcc test/quickTest.c test/unity.c qSortCD.c -o test/quickTest && ./test/quickTest
	
quickRun:
	gcc test/qMain.c qSortCD.c -o qMain
	./qMain

mergeTest:
	gcc test/mergeTest.c test/unity.c mergeSortTest.c -o test/mergeTest && ./test/mergeTest
	
mergeRun:
	gcc test/mMain.c mergeSortTest.c -o mMain
	./mMain

distanceTest:
	gcc test/distanceTest.c test/unity.c editDistance.c -o test/distanceTest && ./test/distanceTest
	
distanceRun:
	gcc test/dMain.c editDistance.c -o dMain
	./dMain

	
.PHONY: quickTest