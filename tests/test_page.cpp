#include <cassert>
#include <iostream>
#include <vector>
#include <fstream>
#include <cstring>
#include "Page.hpp"
#include "StorageManager.hpp"

//cmake --build build; if ($?) { .\build\Debug\tests.exe }

void addingItemMovesSlotOffset() {
    Page page;
    int before = page.header.itemIdWriteOffset;
    page.AddItem(std::vector<char>(16, 'C'));
    assert(page.header.itemIdWriteOffset == before + ItemId::SIZE);
}

//Full page: add 163 items in a loop, then check that HasSpaceForItem returns false.
void  fullPageHasNoSpace() {
    
	const int itemSize = 16;
    const int usable   = Page::PAGE_SIZE - Page::HEADER_SIZE;
    const int maxItems = usable / (itemSize + ItemId::SIZE);
    
    Page page;
	
	for(int i=0; i<maxItems; i++) {
		std::vector<char> item(itemSize, 'A');
		assert(page.HasSpaceForItem(item));
		page.AddItem(item);
	}
	
	std::vector<char> extraItem(itemSize, 'A');
	
	assert(!page.HasSpaceForItem(extraItem));
}

//Size limits: call HasSpaceForItem with 4079, 4080 and limit+1000 bytes on an empty page.
void sizeLimits() {
    
	const int itemIdSize  = ItemId::SIZE;
    const int usable      = Page::PAGE_SIZE - Page::HEADER_SIZE;
    
    Page page;

	std::vector<char> largestItemWeCanFit(usable - itemIdSize, 'A');
	std::vector<char> itemThatExceeds((usable - itemIdSize) + 1, 'A');
	std::vector<char> itemThatExceedsALot((usable - itemIdSize) + 1000, 'A');
	
	assert(page.HasSpaceForItem(largestItemWeCanFit));
	assert(!page.HasSpaceForItem(itemThatExceeds));
	assert(!page.HasSpaceForItem(itemThatExceedsALot));
}

void offsetMovesByItemSize() {
    
    Page page;
	
	int itemSize = 1;

	std::vector<char> item(itemSize, 'A');
	page.AddItem(item);
	
	int calculatedItemOffset   = Page::PAGE_SIZE   - itemSize;
	int calculatedItemIdOffset = Page::HEADER_SIZE + ItemId::SIZE;
	
	assert(page.header.itemWriteOffset   == calculatedItemOffset);
	assert(page.header.itemIdWriteOffset == calculatedItemIdOffset);
}

void offsetMovesByNItemSizeInserts() {
    
    Page page;
	
	int itemSize = 1;
	int nItems   = 10;
	
	for(int i=0; i<nItems; i++) {
		std::vector<char> item(itemSize, 'A');
		page.AddItem(item);
	}
	
	int calculatedItemOffset   = Page::PAGE_SIZE   - (itemSize * nItems);
	int calculatedItemIdOffset = Page::HEADER_SIZE + (ItemId::SIZE * nItems);
	
	assert(page.header.itemWriteOffset   == calculatedItemOffset);
	assert(page.header.itemIdWriteOffset == calculatedItemIdOffset);
}

void itemBytesAreWrittenAtTheEnd() {
    Page page;
    int itemSize = 16;
	
	page.AddItem(std::vector<char>(itemSize, 'A'));

    for (int i = Page::PAGE_SIZE - itemSize; i < Page::PAGE_SIZE; i++) {
        assert(page.items[i] == 'A');     // all 16 bytes are 'A'
    }
    assert(page.items[Page::PAGE_SIZE - itemSize - 1] == 0);   // the byte before is untouched
}

void initDBFile(const char* filename) {
	std::ofstream testDBFile(filename);
}

//Flush and reload: create an empty file first with std::ofstream("test.mdb"); (needs <fstream>).
//Then flush a page, get it back with getPage(0) and compare both offsets.
void flushAndGet() {
    
	const char* filename = "./db_test.mdb";
	initDBFile(filename);
	
    int pageNumber = 0;

    Page page = Page();
    page.pageNumber = pageNumber;

    std::vector<char> item0(16, 'A');
    std::vector<char> item1(16, 'B');
    std::vector<char> item2(16, 'C');
    std::vector<char> item3(16, 'D');

    page.AddItem(item0);
    page.AddItem(item1);
    page.AddItem(item2);
    page.AddItem(item3);

    StorageManager storageManager = StorageManager(filename, filename);
    storageManager.flushPage(page);
    
	Page retrievedPage = storageManager.getPage(pageNumber);
	
	int expectedItemWriteOffset;
	int expectedItemIdWriteOffset;

	std::memcpy(&expectedItemWriteOffset, page.items.data(), sizeof(int));
	std::memcpy(&expectedItemIdWriteOffset, page.items.data() + sizeof(int), sizeof(int));

	//check itemId offset
	assert(retrievedPage.header.itemWriteOffset   == expectedItemWriteOffset);
	assert(retrievedPage.header.itemIdWriteOffset == expectedItemIdWriteOffset);

	assert(retrievedPage.header.itemWriteOffset   == page.header.itemWriteOffset);
	assert(retrievedPage.header.itemIdWriteOffset == page.header.itemIdWriteOffset);

}

int main() {
    addingItemMovesSlotOffset();
    fullPageHasNoSpace();
    sizeLimits();
    offsetMovesByItemSize();
    offsetMovesByNItemSizeInserts();
    itemBytesAreWrittenAtTheEnd();
	flushAndGet();
    std::cout << "all tests passed" << std::endl;
}