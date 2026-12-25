# Test data

Small files used by `test_rom.cpp`. They are plain bytes, not real games.

| File | Contents |
|---|---|
| `known_bytes.bin` | 16 bytes: `0x01, 0x02, ..., 0x10` (each byte is its position + 1) |
| `empty.bin` | 0 bytes |

They use `.bin` rather than `.gb` because `.gitignore` excludes `*.gb` files.

In tests, build paths from `GB_TEST_DATA_DIR` (set in `tests/CMakeLists.txt`):

    std::filesystem::path path = std::filesystem::path(GB_TEST_DATA_DIR) / "known_bytes.bin";
