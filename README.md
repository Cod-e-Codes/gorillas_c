# Gorillas C

This is a C port of the classic QBasic game Gorillas, using SDL2.

## Build Instructions

Make sure SDL2 is installed on your system.

```bash
# On Linux
gcc -o gorillas gorilla.c -lSDL2 -lm

# On Windows (MinGW)
gcc -o gorillas.exe gorilla.c -lmingw32 -lSDL2main -lSDL2 -lm
```

## Run

```bash
./gorillas
```

## License

This project is licensed under the MIT License.
