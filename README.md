# Countdown Penguin Timer 🐧⏱️

A fun and colorful terminal countdown timer featuring an animated ASCII penguin and confetti celebration!

![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)

## Features

- ⏱️ **Flexible time formats**: Support for hours, minutes, and seconds (e.g., `5m`, `1h30m`, `45s`)
- 🐧 **Animated penguin**: Watch a cute ASCII penguin waddle across your terminal
- 🎨 **Colorful display**: Large ASCII countdown numbers with vibrant colors
- 🎉 **Celebration mode**: Colorful confetti burst when countdown completes
- 🔔 **Audio alert**: Terminal beep when time is up
- 📝 **Custom titles**: Add a personalized title to your countdown with: `-title "<text-here>"`
- ⌨️ **User-friendly**: Press any key to exit after completion

## Prerequisites

- **GCC compiler** (or any C compiler)
- **ncurses library** (for terminal graphics)
- Linux/Unix-based operating system

### Installing Dependencies

**Debian/Ubuntu:**
```bash
sudo apt-get update
sudo apt-get install gcc libncurses5-dev
```

**Fedora/RHEL/CentOS:**
```bash
sudo yum install gcc ncurses-devel
```

**Arch Linux:**
```bash
sudo pacman -S gcc ncurses
```

## Installation

### Quick Install (System-wide)

```bash
# Clone or download the source code
# Navigate to the directory containing countdown-penguin.c and Makefile

# Check dependencies
make check-deps

# Build the program
make

# Install (requires sudo for system-wide installation)
sudo make install
```

The Makefile provides several targets:
- `make` or `make all` - Builds the countdown-penguin binary
- `make install` - Installs the binary to $(PREFIX)/bin (default: /usr/local/bin)
- `make uninstall` - Removes the installed binary
- `make clean` - Removes build artifacts
- `make check-deps` - Verifies gcc and ncurses are installed
- `make help` - Shows all available targets and usage examples

### User-only Install (No sudo required)

```bash
# Build the program
make

# Install to your home directory
PREFIX=~/.local make install

# Make sure ~/.local/bin is in your PATH
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

### Custom Installation Location

```bash
make
PREFIX=/your/custom/path make install
```

## Usage

### Basic Usage

```bash
countdown-penguin <time>
```

### Time Format Examples

```bash
countdown-penguin 5m              # 5 minutes
countdown-penguin 30s             # 30 seconds
countdown-penguin 1h              # 1 hour
countdown-penguin 2h30m           # 2 hours 30 minutes
countdown-penguin 1h15m30s        # 1 hour 15 minutes 30 seconds
countdown-penguin 10              # 10 minutes (default unit)
```

### With Custom Title

```bash
countdown-penguin 5m -title "Coffee Break"
countdown-penguin 25m -title "Pomodoro Session"
countdown-penguin 10s -title "Break time!"
```

### Interactive Controls

- **During countdown**: Press `q` or `Ctrl+C` to exit early
- **After completion**: Press any key to exit

## Examples

### Quick 5-minute break timer
```bash
countdown-penguin 5m -title "Take a break!"
```

### Pomodoro timer (25 minutes work)
```bash
countdown-penguin 25m -title "Focus Time"
```

### Short reminder (30 seconds)
```bash
countdown-penguin 30s -title "Check the oven!"
```

### Long session (1.5 hours)
```bash
countdown-penguin 1h30m -title "Study Session"
```

## Uninstallation

```bash
sudo make uninstall
```

Or if installed to custom location:
```bash
PREFIX=~/.local make uninstall
```

## Building from Source

If you want to manually compile without using the Makefile:

```bash
gcc -Wall -O2 -o countdown-penguin countdown-penguin.c -lncurses
```

## Troubleshooting

### "command not found" after installation
- Make sure the installation directory is in your `PATH`
- For system-wide install: `/usr/local/bin` should be in your PATH
- For user install: Add `~/.local/bin` to your PATH

### Colors not displaying correctly
- Ensure your terminal supports 256 colors
- Try a different terminal emulator (e.g., gnome-terminal, konsole, alacritty)

### "cannot find -lncurses" error
- Install ncurses development package:
  - Debian/Ubuntu: `sudo apt-get install libncurses5-dev`
  - Fedora/RHEL: `sudo yum install ncurses-devel`

### Beep not working
- Check your terminal's audio settings
- Some terminals have audio notifications disabled by default

## Development

### Project Structure

```
countdown-penguin/
├── countdown-penguin.c  # Main source code
├── Makefile            # Build and installation script
└── README.md           # This file
```

### Building for Development

```bash
# Build with debug symbols
make CFLAGS="-Wall -g"

# Clean build artifacts
make clean

# Rebuild from scratch
make clean && make
```

## Contributing

Contributions are welcome! Feel free to:
- Report bugs
- Suggest new features
- Submit pull requests
- Improve documentation

## License

This project is released under the GNU General Public License v3.0. See the LICENSE file for details.

You are free to use, modify, and distribute this software under the terms of the GPL v3.

## Credits

Created with ❤️ for Linux terminal enthusiasts who need a fun way to track time!

## Changelog

### Version 1.0 (Initial Release)
- Flexible time format parsing (hours, minutes, seconds)
- Animated ASCII penguin
- Large countdown display
- Colorful confetti celebration
- Custom title support
- Terminal beep alert
- Cross-platform Linux support

---

**Enjoy your countdown! 🎉**