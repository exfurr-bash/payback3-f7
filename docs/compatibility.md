# Compatibility fix for 1.2.1 Beta

**English** · [Português (Brasil)](compatibility.pt-BR.md) · [Installation](../README.md)

Versions 1.3 and 1.4 Beta include a native fix. This standalone tool is for 1.2.1 Beta only.

F7 already includes the `open_memstream` implementation. Use the standalone tool to test the fix without the menu. Close the game and back up `game-data` before testing.

From the repository root, set `GAME` to your 1.2.1 Beta folder as shown in the [installation guide](../README.md) and run the following commands.

```bash
clang -target x86_64-pc-windows-msvc -O2 -ffreestanding -fno-builtin \
    -fno-stack-protector -funwind-tables -Wall -Wextra -Werror \
    -c Menu/memstream.c -o Compat/memstream.obj
python3 -B Compat/apply.py "$GAME"
(cd "$GAME" && wine "./Payback 3 - Compat.exe")
```

The tool verifies the executable and library using SHA-256 and creates a separate output file. If you have the older beta mod named `Payback 3 - Mod.exe`, use `--legacy-mod` to build `Payback 3 - Mod Fix.exe` instead.

The implementation uses a temporary runtime file to collect data. When the game calls `fflush` or `fclose`, it updates the buffer and length visible to the game. Other calls go to the original dispatcher. This implementation covers the cases observed in the port and depends on `tmpfile()` being available in Windows or Wine.

Run `sh test.sh` for native tests of binary writes, seeking, closing, empty buffers and concurrent streams. Verify saving and loading with a disposable game profile before using important progress.
