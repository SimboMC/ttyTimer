# ttyTimer

A small Pomodoro timer and clock for the terminal, written in C.

- Big block digits, centered in your terminal
- Switches between focus and break, with a progress bar
- Clock mode to show the current time
- Custom colors

### in Clock Mode
![Clock](pics/Clock.png)
### in Timer Mode
![Timer](pics/Timer.png)

## Build

You need Linux, `gcc`, `make` and a terminal with truecolor support.

```sh
git clone https://github.com/SimboMC/ttyTimer
cd ttyTimer
make
./build/ttyTimer
```

Press `q` to quit.

## Options

| Option       | Description               | Default |
|--------------|---------------------------|---------|
| `-t <mins>`  | Focus duration (1 to 5999) | 25      |
| `-b <mins>`  | Break duration (1 to 5999) | 5       |
| `-c <color>` | Color name or hex code    | gold    |
| `-C`         | Clock mode                |         |
| `-h`         | Show help                 |         |

Color names: `red`, `green`, `blue`, `gold`, `cyan`, `purple`, `white`.

## Examples

```sh
./build/ttyTimer -t 50 -b 10
./build/ttyTimer -c '#ff66aa'
./build/ttyTimer -C -c cyan
```
