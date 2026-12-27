# PropertyTree

A lightweight C++20 property tree library for hierarchical key-value storage. Properties are organized in a tree structure and accessed via dot-separated paths (configurable delimiter). Each leaf node stores a typed value (`int`, `double`, `string`, `bool`). Intermediate nodes are empty containers when created automatically, but they can also store a value. The library is optimised for simulations but is not suitable for high-performance games.

## Features

- Path-based access with configurable delimiter (e.g. `"vehicle.speed"`)
- Typed leaf nodes: `int`, `double`, `std::string`, `bool`
- Automatic creation of intermediate nodes when setting a property
- Thread-safe node-level access via `std::shared_mutex`
- No external dependencies beyond the C++ standard library, except from testing framework

## Usage

```cpp
#include <propertytree/PropertyTree.h>

int main() {
  PropertyTree tree('.');

  // Set properties — intermediate nodes are created automatically
  tree.setInt("vehicle.speed", 52);
  tree.setDouble("environment.weather.rain_intensity", 0.52);
  tree.setString("route.destination", "Bahnhof");
  tree.setBool("debug.show_info", true);

  // Read values by path
  int health = tree.getInt("vehicle.speed");                              // 52
  double gravity = tree.getDouble("environment.weather.rain_intensity");  // 0.52

  // Setters return a typed node pointer for direct access in hot loops
  IntPropertyNode* node = tree.setInt("vehicle.speed", 0);
  node->setValue(52);  // direct access, no path lookup
}
```

## API Overview

### Public (accessible through the PropertyTree class)
Typically used by the script engine.

| Method | Description |
|--------|-------------|
| `PropertyTree(char delimiter)` | Construct a tree with the given path delimiter |
| `PropertyTree::setInt/setDouble/setString/setBool(path, value)` | Create or update a typed property |
| `PropertyTree::getInt/getDouble/getString/getBool(path)` | Read a typed value by path, throws if the path does not exist or the type does not match |

### Internal (accessible through the PropertyNode class)
The following API methods are only accessible directly over the PropertyNode class. They must only be used by the core and must not be exposed to a script engine.

| Method | Description |
|--------|-------------|
| `PropertyNode::getChild(key)` | Return a direct child by key. |
| `PropertyNode::getChildren()` | Get all direct children of a node |
| `PropertyNode::addIntProperty/addDoubleProperty/addStringProperty/addBoolProperty/(key, value)` or `PropertyNode::addEmptyProperty(key)` | Create a new property and return a pointer for direct access. |
| `PropertyNode::deleteChild(key)` | Delete a child node by key |
| `PropertyNode::deleteAllChildren()` | Delete all children |


## Building

Build with CMake presets (requires [Ninja](https://ninja-build.org/)):

```bash
cmake --preset linux-debug
cmake --build build
```

For a release build, use the `linux-release` preset.
On Windows under MSYS2 UCRT64, use the `msys2-ucrt64-debug` / `msys2-ucrt64-release` presets.

## Testing

Tests use [doctest](https://github.com/doctest/doctest) v2.5.3, fetched automatically via CMake `FetchContent` during configuration (network required on first configure).

```bash
cmake --preset linux-debug
cmake --build build
ctest --test-dir build
```

## Integration

Use CMake `FetchContent` to consume this library from another project:

```cmake
include(FetchContent)
FetchContent_Declare(
    propertytree
    GIT_REPOSITORY https://github.com/lugafner/kasim-propertytree.git
    GIT_TAG        v0.0.1
)
FetchContent_MakeAvailable(propertytree)

target_link_libraries(my_app PRIVATE propertytree)
```

## License

GNU GENERAL PUBLIC LICENSE Version 3
