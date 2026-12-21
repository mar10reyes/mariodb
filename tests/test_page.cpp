#include <cassert>
#include <iostream>
#include <vector>
#include "Page.hpp"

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

//Size limits: call HasSpaceForItem with 4079, 4080 and 5000 bytes on an empty page.
void  sizeLimits() {
    
	const int bytesToTest = 16;
	const int itemIdSize  = ItemId::SIZE;
    const int usable      = Page::PAGE_SIZE - Page::HEADER_SIZE;
    
    Page page;
	
	std::vector<char> itemThatFits(usable - (bytesToTest + itemIdSize), 'A');
	std::vector<char> itemWithExactLimit(usable - itemIdSize, 'A');
	std::vector<char> itemThatExceeds(usable + (bytesToTest + itemIdSize), 'A');
	
	assert(page.HasSpaceForItem(itemThatFits));
	assert(page.HasSpaceForItem(itemWithExactLimit));
	assert(!page.HasSpaceForItem(itemThatExceeds));
}

int main() {
    addingItemMovesSlotOffset();
    fullPageHasNoSpace();
    sizeLimits();
    std::cout << "all tests passed" << std::endl;
}