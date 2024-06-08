quickTest:
	gcc test/quickTest.c test/unity.c qSortCD.c -o test/quickTest && ./test/quickTest
	
quickRun:
	gcc qSortMain.c

mergeTest:
	gcc test/mergeTest.c test/unity.c mergeSortTest.c -o test/mergeTest && ./test/mergeTest
	
mergeRun:
	gcc mSortMain.c	

	
.PHONY: quickTest