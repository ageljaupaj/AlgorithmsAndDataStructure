quickTest:
	gcc test/quickTest.c test/unity.c qSortCD.c -o test/quickTest && ./test/quickTest
	
quickRun:
	gcc qSortMain.c 
	
.PHONY: quickTest