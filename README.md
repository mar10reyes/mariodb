# mariodb

A database management system written from scratch in C++, to learn how databases work on the inside.

No libraries, no shortcuts: just bytes, pages and files. It's built slowly, one small piece at a time, and the code is kept simple enough to read and learn from.

> 🚧 **Early stage.** mariodb can store raw items in pages and save those pages to disk. There are no tables or queries yet.

## How it works

Like PostgreSQL and many other databases, mariodb stores data in fixed-size **pages** of 4096 bytes. Each page uses a **slotted page** layout:

```
byte 0      8                                          4096
| header | slots ->          free space         <- items |
           ^ itemIdWriteOffset       itemWriteOffset ^
```

- The **header** keeps two offsets: where the next slot goes and where the next item goes.
- **Slots** grow from the front, one per item, pointing to where the item is.
- **Items** (the actual data) grow from the back.
- The page is full when the two meet in the middle.

This lets a page hold items of different sizes. Once slots are numbered (see task 5 in [TASKS.md](TASKS.md)), items will also be able to move inside a page without breaking references to them.

## What's there

| Component | Status |
|---|---|
| Page: add items, check free space | ✅ |
| StorageManager: save and load pages from a file | ✅ (basic) |
| Read, update and delete items | ⏳ planned |
| Buffer pool: keep pages in memory | ⏳ planned |
| Tables, rows with typed columns | ⏳ planned |
| B+ tree index | ⏳ planned |

The full roadmap and the next tasks are in [TASKS.md](TASKS.md).

## Build and run

You need CMake and a C++17 compiler. On Windows, Visual Studio Build Tools include both: run these from **Developer PowerShell for VS**.

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\tests.exe     # run the tests
.\build\Debug\program.exe   # run mariodb
```

On Linux or macOS, the executables are in `build/` instead of `build\Debug\`.

## Project layout

```
include/    headers: Page, PageHeader, ItemId, StorageManager, BufferPool
src/        implementation, and main.cpp
tests/      tests, using plain assert
TASKS.md    roadmap, current task and notes
```

## Why

Databases look like magic from the outside. Building one, even a small one, is the best way to understand what really happens when you save a row: how it's laid out in bytes, how it gets to disk, and how it's found again.
