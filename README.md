# csnow
csnow is a lightweight terminal snowfall animation written in pure C. It creates randomly positioned falling snowflakes.

## Demo

![csnow snowfall animation](./assests/csnow.gif)


## Installation

1. Download `csnow.exe` from the repository.
2. Move it into a folder where you want to keep it.
3. Add that folder to your Windows user PATH.
4. Open a new terminal.

You can now run the program by typing `csnow` from any directory.

If you haven't added it to PATH, open a terminal in the folder containing the executable and run it with:

```powershell
.\csnow.exe
```

## Usage

```powershell
csnow [NUMBER] [OPTION]
```

`NUMBER` sets the number of snowflakes displayed. The default is 30.

### Examples

| Command | Description |
|---|---|
| `csnow` | Start with 30 snowflakes |
| `csnow 40` | Start with 40 snowflakes |
| `csnow 100` | Start with 100 snowflakes |

### Options

| Option | Description |
|---|---|
| `--help` | Display usage information |
| `--version` | Display the current version |
