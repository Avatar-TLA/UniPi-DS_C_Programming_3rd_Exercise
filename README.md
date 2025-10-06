# 🍕 Pizza Ordering System

A C-based pizza ordering system with admin management and client functionality. Available in both console and GUI versions for Windows.

## Features

**Admin Portal**
- Login with `admin` / `pizza`
- View and search customer orders
- Approve client registrations
- Auto-generate client passwords

**Client Portal**
- User registration and login
- Pizza ordering (Margarita, Special, Barbecue)
- Order confirmation and history

## Quick Start

### Using Makefile (Recommended)
```bash
make                   # Build both console and GUI versions
make console           # Build console version only
make gui               # Build GUI version only
make clean             # Clean all build artifacts
make help              # Show available targets
```

### Using Build Scripts

**Windows (Batch Files)**
```bash
build.bat              # Build console version
build_gui.bat          # Build GUI version
clean.bat              # Clean build artifacts
```

**Unix/Linux/macOS (Shell Scripts)**
```bash
./build.sh             # Build console version
./build_gui.sh         # Build GUI version
./clean.sh             # Clean build artifacts
```

### Running the Applications
```bash
build/pizza_system.exe     # Console version
build/pizza_system_gui.exe # GUI version
```

## Project Structure

```
├── src/                    # Source code
│   ├── main.c             # Console entry point
│   ├── gui_main.c         # GUI entry point
│   ├── pizza_system.h     # Main header file
│   └── ...                # Other source files
├── build/                 # Build output directory
│   ├── obj/               # Object files
│   ├── pizza_system.exe   # Console executable
│   └── pizza_system_gui.exe # GUI executable
├── Makefile               # Cross-platform build system
├── build.bat              # Windows console build
├── build_gui.bat          # Windows GUI build
├── clean.bat              # Windows clean script
├── build.sh               # Unix console build
├── build_gui.sh           # Unix GUI build
├── clean.sh               # Unix clean script
└── README.md
```

## How It Works

1. **Registration**: Client registers → Admin approves → Password auto-generated
2. **Ordering**: Client logs in → Selects pizza → Order confirmed
3. **Management**: Admin can view all orders and search by customer

## Requirements

- C Compiler (GCC/MinGW recommended)
- Make (optional, for using Makefile)
- Windows OS (for GUI version)
- Unix-like OS support (console version)

## Usage

**Admin**: Login with `admin` / `pizza` to manage orders and approve registrations

**Client**: Register new account, wait for approval, then login to order pizzas

## Build System Features

- **Cross-platform Makefile** with automatic directory creation
- **Shell scripts** for Unix/Linux/macOS compatibility  
- **Batch files** for Windows compatibility
- **Clean functionality** removes all build artifacts
- **Organized output** in `build/` directory structure

## Technical Notes

- Modular C architecture with separate files for each feature
- Input validation and memory safety checks
- Cross-platform build system (Windows, Linux, macOS)
- Automatic dependency management via Makefile
- Educational project - not production ready

## License

Free to use and modify.
