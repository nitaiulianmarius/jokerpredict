# jokerPredict

C++20 Windows console application for analyzing Romanian Joker lottery history.

The app reads historical draws from `input.txt` by default, generates number predictions from statistical profiles, and runs rolling backtests that compare predictions with later draws. It can also refresh the local archive from the official remote pages through WinHTTP.

This is an analysis tool, not a game, and lottery predictions are not guarantees.

## Requirements

- Windows
- CMake 3.21 or newer
- GNU Make
- MinGW-w64

## Build

```powershell
make
make debug
make release
make install
make clean
```

`make install` creates `dist/bin/jokerPredict.exe` and copies `input.txt` beside it.

## Run

```powershell
dist\bin\jokerPredict.exe
dist\bin\jokerPredict.exe --profile=medium --source=local
dist\bin\jokerPredict.exe --profile=high --source=remote
```

Options:

- `--profile=medium` or `--profile=high`
- `--source=local` or `--source=remote`

Local mode reads `input.txt`. Remote mode downloads the archive and overwrites `input.txt` with the refreshed local copy.
