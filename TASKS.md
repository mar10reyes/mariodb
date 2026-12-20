# Tasks

Learning project, no deadline. Pick the first open task, finish it, commit, stop.
Fix what's wrong first, then add features.

## Now

### [ ] 2. Replace the print demo with real tests
- Add a `tests` program in CMake, using plain `assert` or doctest (a single header).
- With plain `assert`, use a Debug build: Release turns asserts off.
- First tests to write:
  - Adding an item moves the slot offset by `ItemId::SIZE` and the item offset by the item's size.
  - Exactly 163 items of 16 bytes fit in a page, and the next one is rejected.
  - In an empty page, 4079 bytes fit, 4080 don't, and neither do 5000.
  - Offsets survive a flush and reload (create an empty file first, until task 3 is done).
- Delete `testItemIds` and the commented-out code in `main.cpp`.

**Done when:** the tests pass, and fail if I break `AddItem` on purpose.

## Next

### [ ] 3. Make StorageManager fail loudly
- Today `flushPage` returns `true` but writes nothing if the file doesn't exist.
- Create the file if it's missing, without erasing an existing one.
- Check the stream after open, seek, read and write. Throw on failure.
- Decide what `getPage` does for a page that doesn't exist (today: returns a blank page).

**Done when:** a test flushes to a new file and reads the page back.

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

- [x] 1. Make it build again: compile errors, C++17, strict warnings (2026-12-19, commit 9087923)

## Notes

How to build (from Developer PowerShell for VS 2022):

```
cmake -S . -B build        # only the first time, or after adding/removing .cpp files
cmake --build build        # after every code change
.\build\Debug\program.exe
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
