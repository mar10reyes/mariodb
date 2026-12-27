# Tasks

Learning project, no deadline. Pick the first open task, finish it, commit, stop.
Fix what's wrong first, then add features.

## Now

### [ ] 3. Make StorageManager fail loudly
- Today `flushPage` returns `true` but writes nothing if the file doesn't exist.
- Create the file if it's missing, without erasing an existing one.
- Check the stream after open, seek, read and write. Throw on failure.
- Decide what `getPage` does for a page that doesn't exist (today: returns a blank page).
- Delete the file at the start of `flushAndGet` instead of creating it with `initDBFile`, then remove `initDBFile`.

**Done when:** `flushAndGet` passes without creating the file first.

## Next

### [ ] 4. Keep one way to read and write bytes
- Add `readInt(buffer, offset)` and `writeInt(buffer, offset, value)` using `memcpy`.
- Use them in `UpdateOffsets`, `itemIdToCharVec` and `DeserializePageOffsets`.
- Remove the `_serializedData = itemOffsetInBytes` lines in `StorageManager.cpp`: they can read past the end of the array.
- Make `Page` load its header from its own bytes, and write it when a new page is created.
- Remove the blank page scan in `getPage`.

**Done when:** `SerializationHandler` is deleted and the tests still pass.

### [ ] 5. Split ItemId into Slot and RecordId
- `Slot` (stored in the page): `offset`, `length`, deleted flag. No `pageId`.
- `RecordId` (returned to callers): `pageId`, `slotNumber` (0, 1, 2...), not a byte offset.
- Why: an item can move inside its page without breaking references to it, and storing the length makes items readable.
- The slot size changes, so update the numbers in the tests from task 2.

**Done when:** `AddItem` returns slot numbers 0, 1, 2 and each stored slot has the right offset and length.

## Later (features, roughly in order)

- [ ] `GetItem`: read an item back by its `RecordId`
- [ ] `DeleteItem`: mark the slot as deleted
- [ ] Page compaction: reclaim the space of deleted items
- [ ] `UpdateItem`: same size first, then different sizes
- [ ] Files with many pages: allocate a new page when the current one is full
- [ ] Buffer pool: keep pages in memory, track changed pages, evict old ones
- [ ] Table scan: go through every item in every page
- [ ] Rows with typed columns (int, string) instead of raw bytes
- [ ] B+ tree index

## Done

- [x] 2. Replace the print demo with real tests: 7 tests for offsets, space limits, item bytes and flush/reload (2026-12-27)
- [x] 1. Make it build again: compile errors, C++17, strict warnings (2026-12-19, commit 9087923)

## Notes

How to build (from Developer PowerShell for VS 2022):

```
cmake -S . -B build        # only the first time, or after adding/removing .cpp files
cmake --build build        # after every code change
.\build\Debug\program.exe
```

Build and run the tests:

```
cmake --build build; if ($?) { .\build\Debug\tests.exe }
```

Page layout (4096 bytes):

```
byte 0      8                                          4096
| header | slots ->          free space         <- items |
           ^ itemIdWriteOffset       itemWriteOffset ^
```

- After writing something, move its pointer by the number of bytes written (the size, not the position).
- `size_t` can't go negative: 5 - 8 wraps around to a huge number. Be careful when subtracting.
- A clean build doesn't mean correct code. Tests catch what the compiler can't.
- Biggest item in an empty page = `PAGE_SIZE - HEADER_SIZE - ItemId::SIZE` = 4079 (every item also needs a 9-byte slot).
- Test the tests: break the code on purpose, one change at a time. If no test fails, that part isn't tested.
- Test right at the limit (4079 fits, 4080 doesn't), not far past it.
- Bytes to `int`: use `memcpy(&value, bytes, sizeof(int))`. `reinterpret_cast<int>(bytes)` gives the address, not the value.
- `#include "MyFile.hpp"` for my own files, `#include <vector>` for system and library headers.
