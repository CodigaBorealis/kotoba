# Kotoba
## THIS PROJECT IS STILL UNDER ACTIVE DEVELOPMENT

> Kotoba is a lightweight 2D game engine built with C++, designed primarily for creating visual novels and simple 2D games.
Its goal is to make game development more accessible to beginners through an intuitive editor, a straightforward API, and AngelScript scripting support.

## Features
- ECS architecture with built-in prefabs for quick prototyping and component customization.
- Expressive and explicit API designed to be easy to understand and use.
- Native C++ performance for efficient execution.

## Development Roadmap

Kotoba is still under active development. Here's what is currently being worked on:

  - JSON serialization for scenes.
  - Editor development.
  - AngelScript embedding.

## Getting Started

**Platform Support:** Currently tested on Arch Linux. Other Linux distributions may work, but have not yet been tested.

Windows support is planned for the future.
## Requirements

  - CMake
  - A C++ compiler
  - Raylib
  - nlohmann/json
1. **Clone the repository:**
```bash
git clone https://github.com/CodigaBorealis/Kotoba.git
cd Kotoba
```
2. **Install required dependencies (Arch Linux):**
```bash
sudo pacman -S raylib nlohmann-json

```
3. **Build the project:**
```bash
mkdir build && cd build
cmake ..
make
```
4. **Run the executable:**

```bash
./Kotoba
```
## Dependencies

Kotoba wouldn't be possible without these projects:

- [Raylib]  
- [nlohmann/json] 
- [Angelscript]

## License

This project is licensed under the MIT License.

**Feel free to fork the project, experiment with it, or contribute!**

[//]: # (These are reference links used in the body of this note and get stripped out when the markdown processor does its job. There is no need to format nicely because it shouldn't be seen. Thanks SO - http://stackoverflow.com/questions/4823468/store-comments-in-markdown-syntax)

   [Raylib]: <https://github.com/raysan5/raylib>
   [nlohmann/json]: <https://github.com/raysan5/raylib>
   [angelscript]: <https://www.angelcode.com/angelscript/>
